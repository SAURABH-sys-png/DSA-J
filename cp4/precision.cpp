#include <bits/stdc++.h>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <time.h>
#endif
using namespace std;
typedef long long ll;

static chrono::steady_clock::time_point T_START = chrono::steady_clock::now();
static double TLCPU = 4.45, TLWALL = 7.5;
static inline double cpuSeconds() {
#ifdef _WIN32
  FILETIME c, e, k, u;
  GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
  ULARGE_INTEGER K, U;
  K.LowPart = k.dwLowDateTime;
  K.HighPart = k.dwHighDateTime;
  U.LowPart = u.dwLowDateTime;
  U.HighPart = u.dwHighDateTime;
  return (double)(K.QuadPart + U.QuadPart) * 1e-7;
#else
  timespec ts;
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
  return ts.tv_sec + ts.tv_nsec * 1e-9;
#endif
}
static inline double wallSeconds() {
  return chrono::duration<double>(chrono::steady_clock::now() - T_START)
      .count();
}
static inline double elapsed() {
  return max(cpuSeconds(), wallSeconds() * (TLCPU / TLWALL));
}
struct Rng {
  uint64_t s;
  explicit Rng(uint64_t seed) : s(seed ? seed : 88172645463325252ULL) {}
  inline uint64_t next() { // splitmix64
    uint64_t z = (s += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
  }
  inline int below(int n) {
    return (int)(((next() >> 32) * (uint64_t)n) >> 32);
  } // [0,n), no division
  inline double unit() {
    return ((next() >> 11) + 0.5) * (1.0 / 9007199254740992.0);
  } // (0,1)
};

// log(u) for u uniform in (0,1): 4096-entry table (only used for the annealing
// threshold)
static double LOGU[4096];
static void initLogTable() {
  for (int i = 0; i < 4096; i++)
    LOGU[i] = log((i + 0.5) / 4096.0);
}

// ---------------------------------------------------------------- input
static vector<char> INB;
static size_t IP = 0;
static void readAll() {
  INB.resize(1 << 22);
  size_t len = 0;
  while (true) {
    if (len == INB.size())
      INB.resize(INB.size() * 2);
    size_t r = fread(INB.data() + len, 1, INB.size() - len, stdin);
    if (r == 0)
      break;
    len += r;
  }
  INB.resize(len);
  INB.push_back(0);
}
static inline void skipWs() {
  while (IP < INB.size() && INB[IP] != 0 && (unsigned char)INB[IP] <= ' ')
    IP++;
}
static ll readLL() {
  skipWs();
  ll x = 0;
  while (INB[IP] >= '0' && INB[IP] <= '9')
    x = x * 10 + (INB[IP++] - '0');
  return x;
}
static double readReal() {
  skipWs();
  ll ip = 0;
  while (INB[IP] >= '0' && INB[IP] <= '9')
    ip = ip * 10 + (INB[IP++] - '0');
  double v = (double)ip;
  if (INB[IP] == '.') {
    IP++;
    ll fr = 0, den = 1;
    while (INB[IP] >= '0' && INB[IP] <= '9') {
      fr = fr * 10 + (INB[IP++] - '0');
      den *= 10;
    }
    v += (double)fr / (double)den;
  }
  return v;
}
a static int n, W; // W = n+1 (matrix stride, index 0 is a zero sentinel)
static ll L0, B;
static double Qsum, invB;
static vector<ll> O, Pin, Pout;
// Teamwork S and mistakes R of each ordered pair stored side by side (one
// 8-byte load gives both; float halves memory traffic). Index 0 is a zero
// sentinel used before the first / after the last agent.
struct SRPair {
  float s, r;
};
static vector<SRPair> SRm; // (n+1)*(n+1)
static vector<vector<int>> succ, pred;
static vector<int> Lw, Rw;   // tightened windows
static vector<int> L0w, R0w; // original windows

// Weights of the three marks in the objective (contest: all 1). Detective
// builds switch one off.
static double WGAIN = 1, WRISK = 1, WBILL = 1;
static int KC = 10;                    // candidate list size
static vector<int> candSucc, candPred; // n+1 rows of KC entries
static inline double SS(int a, int b) { return SRm[a * W + b].s; }
static inline double RR(int a, int b) { return SRm[a * W + b].r; }

// ---------------------------------------------------------------- full
// evaluation
struct Eval {
  bool ok;
  ll cost;
  double G, E, F;
};
static double objective(double G, ll cost, double E) {
  double qg = Qsum + G;
  return WGAIN * log(max(qg, 1e-12)) - WBILL * (double)cost * invB -
         WRISK * 0.002 * E;
}
// perm is 1-indexed with sentinels perm[0] = perm[n+1] = 0
static Eval evaluate(const vector<int> &perm, bool checkBudget = true) {
  Eval e{true, 0, 0, 0, 0};
  vector<int> p(n + 1, 0);
  for (int k = 1; k <= n; k++) {
    int a = perm[k];
    if (a < 1 || a > n || p[a]) {
      e.ok = false;
      return e;
    }
    p[a] = k;
    if (k < L0w[a] || k > R0w[a])
      e.ok = false;
  }
  for (int u = 1; u <= n; u++)
    for (int v : succ[u])
      if (p[u] >= p[v])
        e.ok = false;
  ll T = L0;
  for (int k = 1; k <= n; k++) {
    int a = perm[k];
    e.cost += Pin[a] * T + Pout[a] * O[a];
    T += O[a];
    if (k < n) {
      e.G += SS(a, perm[k + 1]);
      e.E += RR(a, perm[k + 1]);
    }
  }
  if (checkBudget && e.cost > B)
    e.ok = false;
  e.F = objective(e.G, e.cost, e.E);
  return e;
}

// ---------------------------------------------------------------- window
// tightening
static vector<int> topo;
static bool tightenWindows() {
  vector<int> indeg(n + 1, 0);
  for (int u = 1; u <= n; u++)
    for (int v : succ[u])
      indeg[v]++;
  topo.clear();
  for (int u = 1; u <= n; u++)
    if (!indeg[u])
      topo.push_back(u);
  for (size_t h = 0; h < topo.size(); h++)
    for (int v : succ[topo[h]])
      if (--indeg[v] == 0)
        topo.push_back(v);
  if ((int)topo.size() != n)
    return false;
  // transitive closure with bitsets: counts of ancestors / descendants
  vector<bitset<512>> desc(n + 1);
  for (int h = n - 1; h >= 0; h--) {
    int u = topo[h];
    for (int v : succ[u]) {
      desc[u] |= desc[v];
      desc[u][v] = 1;
    }
  }
  vector<int> anc(n + 1, 0);
  for (int u = 1; u <= n; u++)
    for (int v = 1; v <= n; v++)
      if (desc[u][v])
        anc[v]++;
  for (int u = 1; u <= n; u++) {
    Lw[u] = max(Lw[u], 1 + anc[u]);
    Rw[u] = min(Rw[u], n - (int)desc[u].count());
  }
  for (int rep = 0; rep < 3; rep++) {
    for (int u : topo)
      for (int v : succ[u])
        Lw[v] = max(Lw[v], Lw[u] + 1);
    for (int h = n - 1; h >= 0; h--) {
      int u = topo[h];
      for (int v : succ[u])
        Rw[u] = min(Rw[u], Rw[v] - 1);
    }
  }
  return true;
}

// best partners by edge value  S/(Q+G_est) - 0.002 R  (marginal effect on F)
static void buildCandidates() {
  KC = min(KC, n - 1);
  double scale = 1.0 / max(1.0, Qsum + 60.0 * (n - 1));
  candSucc.assign((size_t)(n + 1) * KC, 0);
  candPred.assign((size_t)(n + 1) * KC, 0);
  vector<pair<double, int>> v;
  v.reserve(n);
  for (int a = 1; a <= n; a++) {
    v.clear();
    for (int b = 1; b <= n; b++)
      if (b != a)
        v.push_back({WGAIN * SS(a, b) * scale - WRISK * 0.002 * RR(a, b), b});
    partial_sort(v.begin(), v.begin() + KC, v.end(),
                 greater<pair<double, int>>());
    for (int k = 0; k < KC; k++)
      candSucc[(size_t)a * KC + k] = v[k].second;
    v.clear();
    for (int b = 1; b <= n; b++)
      if (b != a)
        v.push_back({WGAIN * SS(b, a) * scale - WRISK * 0.002 * RR(b, a), b});
    partial_sort(v.begin(), v.begin() + KC, v.end(),
                 greater<pair<double, int>>());
    for (int k = 0; k < KC; k++)
      candPred[(size_t)a * KC + k] = v[k].second;
  }
}

// ---------------------------------------------------------------- greedy
// construction EDF feasibility of scheduling all unscheduled agents into
// positions [k0..n].
static vector<int> byL; // agents sorted by Lw
static bool edfFeasible(int k0, const vector<char> &done) {
  priority_queue<int, vector<int>, greater<int>> pq; // deadlines
  size_t idx = 0;
  for (int t = k0; t <= n; t++) {
    while (idx < byL.size() && Lw[byL[idx]] <= t) {
      int a = byL[idx++];
      if (!done[a])
        pq.push(Rw[a]);
    }
    if (pq.empty())
      return false;
    int r = pq.top();
    pq.pop();
    if (r < t)
      return false;
  }
  return true;
}
// key: smaller is preferred
template <class Less> static vector<int> greedyBuild(Less better) {
  vector<int> perm(n + 2, 0);
  vector<char> done(n + 1, 0);
  vector<int> need(n + 1, 0);
  for (int u = 1; u <= n; u++)
    for (int v : succ[u])
      need[v]++;
  for (int k = 1; k <= n; k++) {
    vector<int> cand;
    for (int a = 1; a <= n; a++)
      if (!done[a] && need[a] == 0 && Lw[a] <= k && Rw[a] >= k)
        cand.push_back(a);
    sort(cand.begin(), cand.end(),
         [&](int a, int b) { return better(a, b, perm[k - 1]); });
    int pick = -1;
    for (int c : cand) {
      done[c] = 1;
      bool ok = edfFeasible(k + 1, done);
      done[c] = 0;
      if (ok) {
        pick = c;
        break;
      }
    }
    if (pick < 0) { // should not happen on valid input: fall back to EDF choice
      int best = -1;
      for (int a = 1; a <= n; a++)
        if (!done[a] && need[a] == 0 && Lw[a] <= k &&
            (best < 0 || Rw[a] < Rw[best]))
          best = a;
      if (best < 0)
        for (int a = 1; a <= n; a++)
          if (!done[a]) {
            best = a;
            break;
          }
      pick = best;
    }
    perm[k] = pick;
    done[pick] = 1;
    for (int v : succ[pick])
      need[v]--;
  }
  return perm;
}

// ---------------------------------------------------------------- brute force
// (small n)
static vector<int> bruteForce() {
  vector<int> a(n);
  iota(a.begin(), a.end(), 1);
  vector<int> best, perm(n + 2, 0);
  double bestF = -1e300;
  do {
    for (int k = 0; k < n; k++)
      perm[k + 1] = a[k];
    Eval e = evaluate(perm);
    if (e.ok && e.F > bestF) {
      bestF = e.F;
      best = perm;
    }
  } while (next_permutation(a.begin(), a.end()));
  return best;
}

// ---------------------------------------------------------------- local search
// state
struct State {
  vector<int> perm, pos;
  vector<ll> PO, PP; // prefix sums of O and Pin over positions
  ll cost = 0;
  double G = 0, E = 0;

  void init(const vector<int> &p) {
    perm = p;
    perm[0] = 0;
    perm[n + 1] = 0;
    pos.assign(n + 1, 0);
    PO.assign(n + 2, 0);
    PP.assign(n + 2, 0);
    for (int k = 1; k <= n; k++) {
      pos[perm[k]] = k;
      PO[k] = PO[k - 1] + O[perm[k]];
      PP[k] = PP[k - 1] + Pin[perm[k]];
    }
    Eval e = evaluate(perm, false);
    cost = e.cost;
    G = e.G;
    E = e.E;
  }
  void refresh(int lo, int hi) {
    for (int k = lo; k <= hi; k++) {
      pos[perm[k]] = k;
      PO[k] = PO[k - 1] + O[perm[k]];
      PP[k] = PP[k - 1] + Pin[perm[k]];
    }
  }
  void resyncGE() {
    G = 0;
    E = 0;
    for (int k = 1; k < n; k++) {
      G += SS(perm[k], perm[k + 1]);
      E += RR(perm[k], perm[k + 1]);
    }
  }

  // ---- move 0: block swap  X=[i..m], Y=[m+1..j]  ->  Y X
  inline void dBlock(int i, int m, int j, ll &dC, double &dG,
                     double &dE) const {
    ll OX = PO[m] - PO[i - 1], PX = PP[m] - PP[i - 1];
    ll OY = PO[j] - PO[m], PY = PP[j] - PP[m];
    dC = OY * PX - OX * PY;
    int a = perm[i - 1], x1 = perm[i], xk = perm[m], y1 = perm[m + 1],
        yk = perm[j], b = perm[j + 1];
    dG =
        SS(a, y1) + SS(yk, x1) + SS(xk, b) - SS(a, x1) - SS(xk, y1) - SS(yk, b);
    dE =
        RR(a, y1) + RR(yk, x1) + RR(xk, b) - RR(a, x1) - RR(xk, y1) - RR(yk, b);
  }
  inline bool okBlock(int i, int m, int j) const {
    int lx = m - i + 1, ly = j - m;
    for (int t = i; t <= m; t++)
      if (t + ly > Rw[perm[t]])
        return false;
    for (int t = m + 1; t <= j; t++)
      if (t - lx < Lw[perm[t]])
        return false;
    if (lx <= ly) {
      for (int t = i; t <= m; t++)
        for (int s : succ[perm[t]]) {
          int ps = pos[s];
          if (ps > m && ps <= j)
            return false;
        }
    } else {
      for (int t = m + 1; t <= j; t++)
        for (int p : pred[perm[t]]) {
          int pp = pos[p];
          if (pp >= i && pp <= m)
            return false;
        }
    }
    return true;
  }
  inline void doBlock(int i, int m, int j) {
    rotate(perm.begin() + i, perm.begin() + m + 1, perm.begin() + j + 1);
    refresh(i, j);
  }

  // ---- move 1: swap positions i < j (j >= i+2)
  inline void dSwap(int i, int j, ll &dC, double &dG, double &dE) const {
    int x = perm[i], y = perm[j];
    ll OZ = PO[j - 1] - PO[i], PZ = PP[j - 1] - PP[i];
    dC = (O[y] * Pin[x] - O[x] * Pin[y]) + (Pin[x] * OZ - O[x] * PZ) +
         (O[y] * PZ - Pin[y] * OZ);
    int a = perm[i - 1], c = perm[i + 1], d = perm[j - 1], b = perm[j + 1];
    dG = SS(a, y) + SS(y, c) + SS(d, x) + SS(x, b) - SS(a, x) - SS(x, c) -
         SS(d, y) - SS(y, b);
    dE = RR(a, y) + RR(y, c) + RR(d, x) + RR(x, b) - RR(a, x) - RR(x, c) -
         RR(d, y) - RR(y, b);
  }
  inline bool okSwap(int i, int j) const {
    int x = perm[i], y = perm[j];
    if (j < Lw[x] || j > Rw[x] || i < Lw[y] || i > Rw[y])
      return false;
    for (int s : succ[x])
      if (pos[s] <= j)
        return false;
    for (int p : pred[y])
      if (pos[p] >= i)
        return false;
    return true;
  }
  inline void doSwap(int i, int j) {
    swap(perm[i], perm[j]);
    refresh(i, j);
  }

  // ---- move 2: reverse positions [i..j]
  inline void dRev(int i, int j, ll &dC, double &dG, double &dE) const {
    ll so = 0, sp = 0;
    dC = 0;
    dG = 0;
    dE = 0;
    for (int t = i; t <= j; t++) {
      int b = perm[t];
      dC += O[b] * sp - Pin[b] * so;
      sp += Pin[b];
      so += O[b];
      if (t < j) {
        int c = perm[t + 1];
        dG += SS(c, b) - SS(b, c);
        dE += RR(c, b) - RR(b, c);
      }
    }
    int a = perm[i - 1], z = perm[j + 1], pi = perm[i], pj = perm[j];
    dG += SS(a, pj) + SS(pi, z) - SS(a, pi) - SS(pj, z);
    dE += RR(a, pj) + RR(pi, z) - RR(a, pi) - RR(pj, z);
  }
  inline bool okRev(int i, int j) const {
    for (int t = i; t <= j; t++) {
      int a = perm[t], np = i + j - t;
      if (np < Lw[a] || np > Rw[a])
        return false;
      for (int s : succ[a])
        if (pos[s] <= j)
          return false;
    }
    return true;
  }
  // ---- soft-constraint violation deltas (precedence edges + window excess)
  static inline int wexc(int a, int p) {
    return p < Lw[a] ? Lw[a] - p : (p > Rw[a] ? p - Rw[a] : 0);
  }
  inline int dVBlock(int i, int m, int j) const {
    int lx = m - i + 1, ly = j - m, d = 0;
    for (int t = i; t <= m; t++) {
      int a = perm[t];
      d += wexc(a, t + ly) - wexc(a, t);
    }
    for (int t = m + 1; t <= j; t++) {
      int a = perm[t];
      d += wexc(a, t - lx) - wexc(a, t);
    }
    if (lx <= ly) {
      for (int t = i; t <= m; t++) {
        int a = perm[t];
        for (int s : succ[a]) {
          int ps = pos[s];
          if (ps > m && ps <= j)
            d++;
        }
        for (int q : pred[a]) {
          int pq = pos[q];
          if (pq > m && pq <= j)
            d--;
        }
      }
    } else {
      for (int t = m + 1; t <= j; t++) {
        int a = perm[t];
        for (int q : pred[a]) {
          int pq = pos[q];
          if (pq >= i && pq <= m)
            d++;
        }
        for (int s : succ[a]) {
          int ps = pos[s];
          if (ps >= i && ps <= m)
            d--;
        }
      }
    }
    return d;
  }
  inline int dVSwap(int i, int j) const {
    int x = perm[i], y = perm[j], d = 0;
    d += wexc(x, j) - wexc(x, i) + wexc(y, i) - wexc(y, j);
    // edges of x (including the x-y edge)
    for (int s : succ[x]) {
      int ps = pos[s];
      if (ps > i && ps <= j)
        d++;
    }
    for (int q : pred[x]) {
      int pq = pos[q];
      if (pq > i && pq <= j)
        d--;
    }
    // edges of y (excluding x)
    for (int q : pred[y]) {
      int pq = pos[q];
      if (pq > i && pq < j)
        d++;
    }
    for (int s : succ[y]) {
      int ps = pos[s];
      if (ps > i && ps < j)
        d--;
    }
    return d;
  }
  inline int dVRev(int i, int j) const {
    int d = 0;
    for (int t = i; t <= j; t++) {
      int a = perm[t];
      d += wexc(a, i + j - t) - wexc(a, t);
      for (int s : succ[a]) {
        int ps = pos[s];
        if (ps >= i && ps <= j)
          d += (ps > t) ? 1 : -1;
      }
    }
    return d;
  }

  inline void doRev(int i, int j) {
    reverse(perm.begin() + i, perm.begin() + j + 1);
    refresh(i, j);
  }
};

// ---------------------------------------------------------------- annealing
struct Proposal {
  int type, i, m, j;
};

static double FAR_P = 0.15, MID_P = 0.25; // current shares of long and medium
                                          // jumps (may follow progress)
static inline int pickDist(Rng &rng, int maxd) {
  // mostly local moves, sometimes long jumps
  if (maxd <= 1)
    return 1;
  double u = rng.unit();
  if (u < 1.0 - FAR_P - MID_P)
    return 1 + rng.below(min(maxd, 8));
  if (u < 1.0 - FAR_P)
    return 1 + rng.below(min(maxd, 40));
  return 1 + rng.below(maxd);
}

static int GUIDED = 35; // percent of guided moves
static double
    SOFTB = 2,
    LAMB1 = 50; // soft budget: start / end penalty weight (0 = hard budget)
static int MIX_INS = 30, MIX_OR = 25, MIX_SW = 30;
// augmented Lagrangian for the budget constraint c = (B - Cost)/B >= 0
static int ALAG = 0;
static double AL_LAM0 = 0.0, AL_MU0 = 0.01, alLam = 0, alMu = 0.01;
static inline double
alPsi(double t) { // psi(t, lambda; mu), Nocedal & Wright (17.56)
  return (t - alMu * alLam <= 0) ? (-alLam * t + t * t / (2 * alMu))
                                 : (-alMu * alLam * alLam / 2);
}
static double
    REHEAT = 0,
    STAG = 0.12; // reheat factor on stagnation (0 = off), stagnation window
static ll cntReheat = 0;
static int RESTARTS = 1, RESTART_AUTO = 1, RESTART_NMAX = 100,
           RESTART_SCALE = 400; // independent SA runs  // random move mix in
                                // percent; the rest are short reversals
static int BLOCKMAX = 64;       // longest block moved as a unit
static int GSCAN = 0;           // percent of scanning guided moves
static int SOFT = 0;            // soft constraints in the main anneal
static double
    LAM0MUL = 1.0,
    LAM1MUL = 200.0; // penalty per violation unit, relative to base temperature
// make the agent at position pb (block of length k starting there) follow agent
// at position pa
static inline bool blockAfter(int pa, int pb, int k, Proposal &pr) {
  if (pb + k - 1 > n)
    return false;
  if (pb > pa) { // block [pb..pb+k-1] moves left to pa+1
    if (pb == pa + 1)
      return false;
    pr = {0, pa + 1, pb - 1, pb + k - 1};
    return true;
  }
  // pb < pa: block must not contain pa
  if (pb + k - 1 >= pa)
    return false;
  pr = {0, pb, pb + k - 1, pa};
  return true;
}
// make the block ending at position pb (length k) precede agent at position pa
static inline bool blockBefore(int pa, int pb, int k, Proposal &pr) {
  int st = pb - k + 1;
  if (st < 1)
    return false;
  if (pb < pa) { // block moves right to end at pa-1
    if (pb == pa - 1)
      return false;
    pr = {0, st, pb, pa - 1};
    return true;
  }
  if (st <= pa)
    return false; // block contains pa
  pr = {0, pa, st - 1, pb};
  return true;
}

static bool propose(Rng &rng, Proposal &pr, const State &st) {
  int r = rng.below(100);
  if (r < GUIDED) {
    int a = 1 + rng.below(n);
    int pa = st.pos[a];
    int k;
    int rk = rng.below(8);
    if (rk < 4)
      k = 1;
    else if (rk < 6)
      k = 2 + rng.below(7);
    else
      k = 1 + rng.below(min(n - 1, BLOCKMAX));
    if (rng.below(2)) {
      int b = candSucc[(size_t)a * KC + rng.below(KC)];
      int pb = st.pos[b];
      if (rng.below(2))
        return blockAfter(pa, pb, k, pr); // pull b (+followers) after a
      // or move a (+its predecessors) to just before b
      return blockBefore(pb, pa, k, pr);
    } else {
      int b = candPred[(size_t)a * KC + rng.below(KC)];
      int pb = st.pos[b];
      if (rng.below(2))
        return blockBefore(pa, pb, k, pr); // pull b (+predecessors) before a
      return blockAfter(pb, pa, k, pr);    // move a (+followers) after b
    }
  }
  r = rng.below(100);
  if (r < MIX_INS) { // insert single element forward or backward
    if (rng.below(2)) {
      int i = 1 + rng.below(n - 1);
      int j = i + pickDist(rng, n - i);
      pr = {0, i, i, j};
    } else {
      int j = 2 + rng.below(n - 1);
      int i = j - pickDist(rng, j - 1);
      pr = {0, i, j - 1, j};
    }
    return true;
  } else if (r < MIX_INS + MIX_OR) { // or-opt / segment insertion: move a block
                                     // forward/backward
    int k = rng.below(2) ? 2 + rng.below(5)
                         : 2 + rng.below(max(1, min(n - 2, BLOCKMAX)));
    if (k >= n)
      return false;
    if (rng.below(2)) {
      int i = 1 + rng.below(n - k);
      int m = i + k - 1;
      int j = m + pickDist(rng, n - m);
      pr = {0, i, m, j};
    } else {
      int j = k + 1 + rng.below(n - k); // block [j-k+1..j], need j-k >= 1
      int lo = j - k + 1;
      int i = lo - pickDist(rng, lo - 1);
      pr = {0, i, j - k, j};
    }
    return true;
  } else if (r < MIX_INS + MIX_OR + MIX_SW) { // swap
    if (n < 3)
      return false;
    int i = 1 + rng.below(n - 2);
    int d = 1 + pickDist(rng, n - i - 1); // >=2
    if (d < 2)
      d = 2;
    int j = i + d;
    if (j > n)
      return false;
    pr = {1, i, 0, j};
    return true;
  } else { // short reversal
    int len = 2 + rng.below(min(n - 1, 12));
    if (len > n)
      return false;
    int i = 1 + rng.below(n - len + 1);
    pr = {2, i, 0, i + len - 1};
    return true;
  }
}

static inline void deltaOf(const State &st, const Proposal &p, ll &dC,
                           double &dG, double &dE) {
  if (p.type == 0)
    st.dBlock(p.i, p.m, p.j, dC, dG, dE);
  else if (p.type == 1)
    st.dSwap(p.i, p.j, dC, dG, dE);
  else
    st.dRev(p.i, p.j, dC, dG, dE);
}
static inline bool feasibleMove(const State &st, const Proposal &p) {
  if (p.type == 0)
    return st.okBlock(p.i, p.m, p.j);
  if (p.type == 1)
    return st.okSwap(p.i, p.j);
  return st.okRev(p.i, p.j);
}
static inline void applyMove(State &st, const Proposal &p) {
  if (p.type == 0)
    st.doBlock(p.i, p.m, p.j);
  else if (p.type == 1)
    st.doSwap(p.i, p.j);
  else
    st.doRev(p.i, p.j);
}

static inline int dVOf(const State &st, const Proposal &p) {
  if (p.type == 0)
    return st.dVBlock(p.i, p.m, p.j);
  if (p.type == 1)
    return st.dVSwap(p.i, p.j);
  return st.dVRev(p.i, p.j);
}

// mode 0: minimise cost only (budget repair). mode 1: maximise F with hard
// budget. first-order version for hot loops: ln(Q+G+dG)-ln(Q+G) ~ dG/(Q+G)
// (|dG|/(Q+G) is ~1e-3)
static inline double moveGainLin(double invQG, int mode, ll dC, double dG,
                                 double dE) {
  if (mode == 0)
    return -(double)dC * invB;
  return WGAIN * dG * invQG - WBILL * (double)dC * invB - WRISK * 0.002 * dE;
}
static inline double moveGain(const State &st, int mode, ll dC, double dG,
                              double dE) {
  if (mode == 0)
    return -(double)dC * invB;
  double qg = Qsum + st.G;
  double gq = (qg > 1e-12 && qg + dG > 1e-12)
                  ? log1p(dG / qg)
                  : (log(max(qg + dG, 1e-12)) - log(max(qg, 1e-12)));
  return WGAIN * gq - WBILL * (double)dC * invB - WRISK * 0.002 * dE;
}

static int KSCAN = 24; // block lengths scanned by a guided move
// Guided 3-opt style move: fix one new edge (a->b from candidate lists) and
// scan the block length so that the other two new edges are as good as
// possible. Returns false if nothing applicable.
static bool proposeGuidedBest(Rng &rng, const State &st, int mode,
                              Proposal &best, ll &bdC, double &bdG, double &bdE,
                              double &bg) {
  int a = 1 + rng.below(n);
  int pa = st.pos[a];
  int dir = rng.below(4);
  int b = (dir < 2) ? candSucc[(size_t)a * KC + rng.below(KC)]
                    : candPred[(size_t)a * KC + rng.below(KC)];
  int pb = st.pos[b];
  bool found = false;
  bg = -1e300;
  for (int k = 1; k <= KSCAN; k++) {
    Proposal pr;
    bool ok;
    if (dir == 0)
      ok = blockAfter(pa, pb, k, pr); // b..(k) after a
    else if (dir == 1)
      ok = blockBefore(pb, pa, k, pr); // ..a (k) before b
    else if (dir == 2)
      ok = blockBefore(pa, pb, k, pr); // ..b (k) before a
    else
      ok = blockAfter(pb, pa, k, pr); // a..(k) after b
    if (!ok) {
      if (k == 1)
        continue;
      else
        break;
    }
    ll dC;
    double dG, dE;
    st.dBlock(pr.i, pr.m, pr.j, dC, dG, dE);
    double g = moveGain(st, mode, dC, dG, dE);
    if (mode == 1 && st.cost + dC > B)
      continue;
    if (g > bg) {
      bg = g;
      best = pr;
      bdC = dC;
      bdG = dG;
      bdE = dE;
      found = true;
    }
  }
  return found;
}

static int BID = 24; // best-insertion scan distance
static int PBI = 30; // percent of best-insertion proposals
// Take a block of 1-4 agents, scan every legal target within +-BID positions
// with exact O(1) deltas (prefix sums for the bill, 6 edge lookups), return the
// best target. All constraints (windows, precedence, budget) are enforced
// during the scan.
static bool proposeBestInsert(Rng &rng, const State &st, int mode,
                              Proposal &best, ll &bdC, double &bdG, double &bdE,
                              double &bg) {
  int k = 1;
  if (rng.below(10) >= 7)
    k = 2 + rng.below(3);
  if (k >= n)
    k = 1;
  int i = 1 + rng.below(n - k + 1);
  int e = i + k - 1;
  bool found = false;
  bg = -1e300;
  const vector<int> &P = st.perm;
  const double invQG = 1.0 / max(1e-12, Qsum + st.G);
  ll OB = st.PO[e] - st.PO[i - 1], PB = st.PP[e] - st.PP[i - 1]; // block sums
  // right: X = block [i..e], Y = [e+1..j]
  {
    int lim = n;
    for (int t = i; t <= e; t++) {
      int a = P[t];
      lim = min(lim, Rw[a] - t + e);
      for (int sx : succ[a]) {
        int ps = st.pos[sx];
        if (ps > e && ps - 1 < lim)
          lim = ps - 1;
      }
    }
    int jmax = min(lim, e + BID);
    int a = P[i - 1], x1 = P[i], xk = P[e];
    const double bG = -SS(a, x1), bE = -RR(a, x1);
    for (int j = e + 1; j <= jmax; j++) {
      int y = P[j];
      if (j - k < Lw[y])
        break;
      ll dC = (st.PO[j] - st.PO[e]) * PB - OB * (st.PP[j] - st.PP[e]);
      if (mode == 1 && st.cost + dC > B)
        continue;
      int y1 = P[e + 1], b = P[j + 1];
      double dG =
          bG + SS(a, y1) + SS(y, x1) + SS(xk, b) - SS(xk, y1) - SS(y, b);
      double dE =
          bE + RR(a, y1) + RR(y, x1) + RR(xk, b) - RR(xk, y1) - RR(y, b);
      double g = moveGainLin(invQG, mode, dC, dG, dE);
      if (g > bg) {
        bg = g;
        best = {0, i, e, j};
        bdC = dC;
        bdG = dG;
        bdE = dE;
        found = true;
      }
    }
  }
  // left: X = [j..i-1], Y = block [i..e]
  {
    int lim = 1;
    for (int t = i; t <= e; t++) {
      int a = P[t];
      lim = max(lim, Lw[a] - t + i);
      for (int q : pred[a]) {
        int pq = st.pos[q];
        if (pq < i && pq + 1 > lim)
          lim = pq + 1;
      }
    }
    int jmin = max(lim, i - BID);
    int y1 = P[i], yk = P[e], b = P[e + 1];
    const double bG = -SS(yk, b), bE = -RR(yk, b);
    for (int j = i - 1; j >= jmin; j--) {
      int x = P[j];
      if (j + k > Rw[x])
        break;
      ll dC = OB * (st.PP[i - 1] - st.PP[j - 1]) -
              (st.PO[i - 1] - st.PO[j - 1]) * PB;
      if (mode == 1 && st.cost + dC > B)
        continue;
      int a = P[j - 1], xk = P[i - 1];
      double dG =
          bG + SS(a, y1) + SS(yk, x) + SS(xk, b) - SS(a, x) - SS(xk, y1);
      double dE =
          bE + RR(a, y1) + RR(yk, x) + RR(xk, b) - RR(a, x) - RR(xk, y1);
      double g = moveGainLin(invQG, mode, dC, dG, dE);
      if (g > bg) {
        bg = g;
        best = {0, j, i - 1, e};
        bdC = dC;
        bdG = dG;
        bdE = dE;
        found = true;
      }
    }
  }
  return found;
}

static int PGB = 0; // percent of guided best-insertion proposals
// Take agent x and try placing it right after each of its KC best predecessors
// and right before each of its KC best successors (wherever they are), exact
// O(1) delta each; return the best.
static bool proposeGuidedInsert(Rng &rng, const State &st, int mode,
                                Proposal &best, ll &bdC, double &bdG,
                                double &bdE, double &bg) {
  const int x = 1 + rng.below(n);
  const int px = st.pos[x];
  const double invQG = 1.0 / max(1e-12, Qsum + st.G);
  bool found = false;
  bg = -1e300;
  auto consider = [&](int i, int m, int j) {
    if (i < 1 || j > n || m < i || m >= j)
      return;
    ll dC;
    double dG, dE;
    st.dBlock(i, m, j, dC, dG, dE);
    if (mode == 1 && SOFTB <= 0 && st.cost + dC > B)
      return;
    double g = moveGainLin(invQG, mode, dC, dG, dE);
    if (g > bg) {
      bg = g;
      best = {0, i, m, j};
      bdC = dC;
      bdG = dG;
      bdE = dE;
      found = true;
    }
  };
  for (int c = 0; c < KC; c++) {
    int a = candPred[(size_t)x * KC + c], pa = st.pos[a]; // x right after a
    if (pa < px - 1)
      consider(pa + 1, px - 1, px); // x moves left
    else if (pa > px)
      consider(px, px, pa);                               // x moves right
    int b = candSucc[(size_t)x * KC + c], pb = st.pos[b]; // x right before b
    if (pb > px + 1)
      consider(px, px, pb - 1); // x moves right
    else if (pb < px)
      consider(pb, px - 1, px); // x moves left
  }
  return found;
}

// ---------------------------------------------------------------- bad-link
// targeting pot[a] = how much better a's best candidate successor is than its
// current successor (edge value S*alpha - 0.002R with alpha fixed at the
// start). Agents are sampled in proportion to pot via a Fenwick tree, so
// proposals concentrate on the worst hand-offs.
static int PTGT = 0; // percent of targeted proposals
static vector<double> potV, potFen, bestW;
static double potAlpha = 0;
static inline double edgeVal(int a, int b) {
  return WGAIN * potAlpha * SS(a, b) - WRISK * 0.002 * RR(a, b);
}
static inline void fenAdd(int i, double d) {
  for (; i <= n; i += i & -i)
    potFen[i] += d;
}
static inline double fenTotal() {
  double t = 0;
  for (int i = n; i > 0; i -= i & -i)
    t += potFen[i];
  return t;
}
static inline int fenFind(double u) { // smallest index with prefix sum > u
  int pos = 0, LOG = 1;
  while ((LOG << 1) <= n)
    LOG <<= 1;
  for (int step = LOG; step; step >>= 1)
    if (pos + step <= n && potFen[pos + step] <= u) {
      pos += step;
      u -= potFen[pos];
    }
  return min(n, pos + 1);
}
static inline void potSet(const State &st, int a) {
  if (a < 1)
    return;
  int nx = st.perm[st.pos[a] + 1];
  double v = max(0.0, bestW[a] - edgeVal(a, nx)) + 1e-9;
  fenAdd(a, v - potV[a]);
  potV[a] = v;
}
static void potInit(const State &st) {
  if (potAlpha == 0)
    potAlpha = 1.0 / max(1.0, Qsum + 60.0 * (n - 1));
  bestW.assign(n + 1, 0);
  potV.assign(n + 1, 0);
  potFen.assign(n + 1, 0);
  for (int a = 1; a <= n; a++) {
    double bw = 0; // the sentinel (being last) is always available
    for (int c = 0; c < KC; c++)
      bw = max(bw, edgeVal(a, candSucc[(size_t)a * KC + c]));
    bestW[a] = bw;
  }
  for (int a = 1; a <= n; a++)
    potSet(st, a);
}
static inline void potAfterMove(const State &st, const Proposal &p) {
  if (p.type == 0) {
    int ly = p.j - p.m;
    potSet(st, st.perm[p.i - 1]);
    potSet(st, st.perm[p.i + ly - 1]);
    potSet(st, st.perm[p.j]);
  } else if (p.type == 1) {
    potSet(st, st.perm[p.i - 1]);
    potSet(st, st.perm[p.i]);
    potSet(st, st.perm[p.j - 1]);
    potSet(st, st.perm[p.j]);
  } else {
    for (int t = p.i - 1; t <= p.j; t++)
      potSet(st, st.perm[t]);
  }
}
static bool proposeTarget(Rng &rng, const State &st, Proposal &pr) {
  double tot = fenTotal();
  if (tot <= 0)
    return false;
  int a = fenFind(rng.unit() * tot);
  int pa = st.pos[a];
  int b = candSucc[(size_t)a * KC + rng.below(KC)];
  int pb = st.pos[b];
  int k = rng.below(3) == 0 ? 1 + rng.below(4) : 1;
  if (rng.below(2))
    return blockAfter(pa, pb, k, pr); // pull b (and followers) right after a
  return blockBefore(pb, pa, k, pr); // move a (and predecessors) right before b
}

// ---------------------------------------------------------------- ejection
// chains Step 1: pull a candidate partner b right after agent a (guided block
// move). That breaks the link at b's old place: the agent c that preceded b now
// has a new (often bad) successor. Step d>1: repair c by pulling c's best
// candidate successor next to it, and so on. The whole chain is accepted if the
// cumulative exact gain passes the annealing threshold at some depth; otherwise
// every step is undone (a block swap is undone by the inverse swap).
static int CHAIN_PCT = 0, CH_DEPTH = 3;
static ll CHECK_MASK = 511; // clock is read every CHECK_MASK+1 iterations
static int PBI_RAMP = 0, PBI0 = 0, PBI1 = 50;
static int FAR_RAMP = 0;
static double FAR0 = 0.15, FAR1 = 0.03;
static int RELABEL =
    0; // relabel agents by Smith ratio (neutral on the practice tests)
static ll cntChainTry = 0, cntChainAcc = 0;
struct ChainStep {
  Proposal p;
  ll dC;
  double dG, dE;
};
static bool tryChain(Rng &rng, State &st, int mode, double thr, double lamB,
                     ll &totC, double &totG, double &totE) {
  ChainStep stk[8];
  int depth = 0;
  double cum = 0;
  totC = 0;
  totG = 0;
  totE = 0;
  auto penalty = [&](ll c0, ll dC) {
    if (SOFTB <= 0)
      return 0.0;
    double o0 = c0 > B ? (double)(c0 - B) : 0.0,
           o1 = c0 + dC > B ? (double)(c0 + dC - B) : 0.0;
    return lamB * (o1 - o0) * invB;
  };
  int a = 1 + rng.below(n);
  int b = candSucc[(size_t)a * KC + rng.below(KC)];
  for (int d = 0; d < CH_DEPTH; d++) {
    int pa = st.pos[a], pb = st.pos[b];
    if (pb < 2)
      break;
    int c = st.perm[pb - 1]; // agent that loses b as its successor
    Proposal pr;
    if (!blockAfter(pa, pb, 1, pr))
      break;
    ll dC;
    double dG, dE;
    st.dBlock(pr.i, pr.m, pr.j, dC, dG, dE);
    if (mode == 1 && SOFTB <= 0 && st.cost + dC > B)
      break;
    double g = moveGainLin(1.0 / max(1e-12, Qsum + st.G), mode, dC, dG, dE) -
               penalty(st.cost, dC);
    if (!st.okBlock(pr.i, pr.m, pr.j))
      break;
    st.doBlock(pr.i, pr.m, pr.j);
    st.cost += dC;
    st.G += dG;
    st.E += dE;
    stk[depth++] = {pr, dC, dG, dE};
    totC += dC;
    totG += dG;
    totE += dE;
    cum += g;
    if (cum >= thr)
      return true; // accept the chain so far
    if (c == a || c == 0)
      break;
    // next: repair c with its best candidate successor (best by exact gain)
    int bestE = -1;
    double bestG = -1e300;
    double invQG = 1.0 / max(1e-12, Qsum + st.G);
    int pc = st.pos[c];
    for (int t = 0; t < KC; t++) {
      int e = candSucc[(size_t)c * KC + t];
      Proposal q;
      if (!blockAfter(pc, st.pos[e], 1, q))
        continue;
      ll c2;
      double g2, e2;
      st.dBlock(q.i, q.m, q.j, c2, g2, e2);
      double gg = moveGainLin(invQG, mode, c2, g2, e2) - penalty(st.cost, c2);
      if (gg > bestG) {
        bestG = gg;
        bestE = e;
      }
    }
    if (bestE < 0)
      break;
    a = c;
    b = bestE;
  }
  // undo everything (reverse order)
  for (int d = depth - 1; d >= 0; d--) {
    const Proposal &pr = stk[d].p;
    int ly = pr.j - pr.m;
    st.doBlock(pr.i, pr.i + ly - 1, pr.j);
    st.cost -= stk[d].dC;
    st.G -= stk[d].dG;
    st.E -= stk[d].dE;
  }
  return false;
}

static double calibrateT(Rng &rng, State &st, int mode) {
  vector<double> worse;
  for (int it = 0; it < 4000 && worse.size() < 600; it++) {
    Proposal p;
    if (!propose(rng, p, st))
      continue;
    if (!feasibleMove(st, p))
      continue;
    ll dC;
    double dG, dE;
    deltaOf(st, p, dC, dG, dE);
    double g = moveGain(st, mode, dC, dG, dE);
    if (g < 0)
      worse.push_back(-g);
  }
  if (worse.empty())
    return 1e-6;
  sort(worse.begin(), worse.end());
  return worse[worse.size() / 2];
}

static double T0MUL = 0.3, TENDMUL = 0.02;
static ll cntScore = 0, cntBudget = 0, cntInfeas = 0;
static bool CHECK_EVERY = getenv("CHECK_EVERY") != nullptr;
static bool TRACE = getenv("TRACE") != nullptr;

// returns best feasible permutation found
static vector<int> anneal(State &st, int mode, double tEnd, Rng &rng,
                          double startF) {
  vector<int> best = st.perm;
  ll bestCost = st.cost;
  double curF =
      (mode == 0) ? -(double)st.cost * invB : objective(st.G, st.cost, st.E);
  double bestF = (mode == 0) ? curF : startF;
  double tStart = elapsed();
  double base = calibrateT(rng, st, mode);
  if (PTGT > 0)
    potInit(st);
  double T0 = base * T0MUL, T1 = base * TENDMUL;
  double T = T0;
  ll iter = 0, acc = 0;
  double span = max(1e-3, tEnd - tStart);
  const bool soft = (mode == 1 && SOFT);
  double lam0 = base * LAM0MUL, lam1 = max(base * LAM1MUL, 0.01);
  double lam = lam0;
  int V = 0; // current violation units (start is feasible)
  double lastImpT = tStart, nextTrace = tStart, lastImpTemp = T0;
  double schedStart = tStart, schedT0 = T0; // the schedule restarts on reheats
  double invQG = 1.0 / max(1e-12, Qsum + st.G);
  double lamB = SOFTB;
  alLam = AL_LAM0;
  alMu = AL_MU0;
  double alNext = tStart;
  while (true) {
    if ((iter & CHECK_MASK) == 0) {
      double now = elapsed();
      if (now >= tEnd)
        break;
      // stagnation: no new best for a while -> back to the best order, reheat,
      // cool again
      if (mode == 1 && REHEAT > 0 && now - lastImpT > STAG * span &&
          tEnd - now > 0.08 * span && V == 0) {
        st.init(best);
        invQG = 1.0 / max(1e-12, Qsum + st.G);
        if (PTGT > 0)
          potInit(st);
        schedStart = now;
        schedT0 = max(T, lastImpTemp * REHEAT);
        lastImpT = now;
        cntReheat++;
      }
      double prog = (now - tStart) / span;
      if (TRACE && mode == 1 && now >= nextTrace) {
        fprintf(stderr, "trace t=%.2f prog=%.2f T=%.3g curF=%.5f bestF=%.5f\n",
                now, prog, T, objective(st.G, st.cost, st.E), bestF);
        nextTrace = now + span / 12;
      }
      T = (schedStart == tStart)
              ? T0 * pow(T1 / T0, prog)
              : schedT0 * pow(T1 / schedT0, (now - schedStart) /
                                                max(1e-9, tEnd - schedStart));
      lam = lam0 * pow(lam1 / lam0, prog);
      lamB = SOFTB * pow(LAMB1 / max(1e-9, SOFTB), prog);
      if (mode == 1 && PBI_RAMP)
        PBI = (int)(PBI0 + (PBI1 - PBI0) * prog);
      if (mode == 1 && FAR_RAMP) {
        FAR_P = FAR0 + (FAR1 - FAR0) * prog;
        MID_P = 0.25;
      }
      if (ALAG && mode == 1 && now >= alNext) { // lambda <- max(lambda - c/mu,
                                                // 0); shrink mu while violated
        double c = (double)(B - st.cost) * invB;
        alLam = max(alLam - c / alMu, 0.0);
        if (c < 0)
          alMu = max(alMu * 0.7, 1e-6);
        alNext = now + span / 200;
      }
      if (mode == 0 && st.cost <= B)
        break;
    }
    iter++;
    Proposal p;
    ll dC;
    double dG, dE;
    double g;
    bool prechecked = false;
    int pick = rng.below(100);
    if (CHAIN_PCT > 0 && mode == 1 && !soft && rng.below(100) < CHAIN_PCT) {
      cntChainTry++;
      ll tc;
      double tg, te;
      double thrc = T * LOGU[rng.next() >> 52];
      if (tryChain(rng, st, mode, thrc, lamB, tc, tg, te)) {
        cntChainAcc++;
        acc++;
        if (CHECK_EVERY) {
          Eval ce = evaluate(st.perm, mode == 1 && SOFTB <= 0);
          if (!ce.ok || ce.cost != st.cost ||
              fabs(ce.G - st.G) > 1e-6 * (1 + fabs(ce.G)) ||
              fabs(ce.E - st.E) > 1e-6 * (1 + fabs(ce.E))) {
            fprintf(stderr, "CHAIN CHECK FAILED ok %d cost %lld vs %lld\n",
                    (int)ce.ok, ce.cost, st.cost);
            exit(3);
          }
        }
        invQG = 1.0 / max(1e-12, Qsum + st.G);
        if (PTGT > 0)
          potInit(st);
        if (st.cost <= B) {
          curF = objective(st.G, st.cost, st.E);
          if (curF > bestF + 1e-13) {
            bestF = curF;
            best = st.perm;
            lastImpT = elapsed();
            lastImpTemp = T;
          }
        }
      }
      continue;
    }
    if (pick < PBI) {
      if (!proposeBestInsert(rng, st, mode, p, dC, dG, dE, g))
        continue;
      prechecked = true;
    } else if (pick < PBI + PTGT) {
      if (!proposeTarget(rng, st, p))
        continue;
      deltaOf(st, p, dC, dG, dE);
      g = moveGainLin(invQG, mode, dC, dG, dE);
    } else if (pick < PBI + PTGT + PGB) {
      if (!proposeGuidedInsert(rng, st, mode, p, dC, dG, dE, g))
        continue;
    } else if (pick < PBI + PTGT + PGB + GSCAN) {
      if (!proposeGuidedBest(rng, st, mode, p, dC, dG, dE, g))
        continue;
    } else {
      if (!propose(rng, p, st))
        continue;
      deltaOf(st, p, dC, dG, dE);
      g = moveGainLin(invQG, mode, dC, dG, dE);
    }
    if (mode == 1) {
      if (ALAG) { // augmented Lagrangian on the budget (Nocedal & Wright
                  // eq. 17.56-17.58)
        g -= alPsi((double)(B - st.cost - dC) * invB) -
             alPsi((double)(B - st.cost) * invB);
      } else if (SOFTB > 0) { // soft budget: overshoot above B costs lamB per
                              // unit of cost/B
        double over0 = st.cost > B ? (double)(st.cost - B) : 0.0;
        double over1 = st.cost + dC > B ? (double)(st.cost + dC - B) : 0.0;
        g -= lamB * (over1 - over0) * invB;
      } else if (st.cost + dC > B) {
        cntBudget++;
        continue;
      }
    }
    double thr = T * LOGU[rng.next() >> 52];
    int dV = 0;
    if (soft) {
      // violations can drop by at most V: cheap early reject
      if (g + lam * V < thr) {
        cntScore++;
        continue;
      }
      dV = dVOf(st, p);
      if (g - lam * dV < thr) {
        cntScore++;
        continue;
      }
    } else {
      if (g < thr) {
        cntScore++;
        continue;
      }
      if (!prechecked && !feasibleMove(st, p)) {
        cntInfeas++;
        continue;
      }
    }
    applyMove(st, p);
    st.cost += dC;
    st.G += dG;
    st.E += dE;
    invQG = 1.0 / max(1e-12, Qsum + st.G);
    if (PTGT > 0)
      potAfterMove(st, p);
    V += dV;
    if (CHECK_EVERY && V == 0) {
      Eval ce = evaluate(
          st.perm,
          mode == 1 && SOFTB <= 0); // soft budget may overshoot mid-search
      if (!ce.ok || ce.cost != st.cost ||
          fabs(ce.G - st.G) > 1e-6 * (1 + fabs(ce.G)) ||
          fabs(ce.E - st.E) > 1e-6 * (1 + fabs(ce.E))) {
        fprintf(stderr,
                "CHECK FAILED type %d i %d m %d j %d ok %d cost %lld vs %lld\n",
                p.type, p.i, p.m, p.j, (int)ce.ok, ce.cost, st.cost);
        exit(3);
      }
    }
    acc++;
    if ((acc & 65535) == 0)
      st.resyncGE();
    if (mode == 0) {
      if (st.cost < bestCost) {
        bestCost = st.cost;
        best = st.perm;
      }
      if (st.cost <= B)
        break;
    } else if (V == 0 && st.cost <= B) {
      curF = objective(st.G, st.cost, st.E);
      if (curF > bestF + 1e-13) {
        bestF = curF;
        best = st.perm;
        lastImpT = elapsed();
        lastImpTemp = T;
      }
    }
  }
  if (TRACE)
    fprintf(
        stderr,
        "last improvement at t=%.2f of %.2f, reheats %lld, chains %lld/%lld\n",
        lastImpT, tEnd, cntReheat, cntChainAcc, cntChainTry);
  if (getenv("SA_DEBUG"))
    fprintf(stderr,
            "mode %d iters %lld acc %lld T0 %.3g T1 %.3g  rejScore %lld "
            "rejBudget %lld rejInfeas %lld\n",
            mode, iter, acc, T0, T1, cntScore, cntBudget, cntInfeas);
  return best;
}

// ---------------------------------------------------------------- parallel
// tempering R copies of the order at fixed temperatures T_1 < ... < T_R
// (geometric ladder inside the productive band). Each round every copy makes
// PT_SWEEP Metropolis moves at its own temperature, then neighbouring copies
// try to swap temperatures with probability min(1, exp((F_j - F_i)(1/T_i -
// 1/T_j))). The whole ladder cools slowly by PT_COOL over the run.
static int PT_R = 0, PT_SWEEP = 3000;
static double PT_LOW = 0.02, PT_HIGH = 0.3, PT_COOL = 0.3;
static vector<int> ptAnneal(const vector<int> &start, double tEnd, Rng &rng,
                            double startF) {
  const int R = max(2, PT_R);
  vector<State> rep(R);
  for (auto &r : rep)
    r.init(start);
  vector<int> best = start;
  double bestF = startF;
  const double tStart = elapsed(), span = max(1e-3, tEnd - tStart);
  const double base = calibrateT(rng, rep[0], 1);
  vector<double> ladder(R);
  for (int r = 0; r < R; r++)
    ladder[r] = base * PT_LOW * pow(PT_HIGH / PT_LOW, (double)r / (R - 1));
  ll rounds = 0, swaps = 0;
  while (true) {
    const double now = elapsed();
    if (now >= tEnd)
      break;
    const double prog = (now - tStart) / span;
    const double cool = pow(PT_COOL, prog);
    const double lamB = SOFTB * pow(LAMB1 / max(1e-9, SOFTB), prog);
    for (int r = 0; r < R; r++) {
      State &st = rep[r];
      const double T = ladder[r] * cool;
      double invQG = 1.0 / max(1e-12, Qsum + st.G);
      for (int it = 0; it < PT_SWEEP; it++) {
        Proposal p;
        ll dC;
        double dG, dE, g;
        bool prechecked = false;
        int pick = rng.below(100);
        if (pick < PBI) {
          if (!proposeBestInsert(rng, st, 1, p, dC, dG, dE, g))
            continue;
          prechecked = true;
        } else {
          if (!propose(rng, p, st))
            continue;
          deltaOf(st, p, dC, dG, dE);
          g = moveGainLin(invQG, 1, dC, dG, dE);
        }
        if (SOFTB > 0) {
          double over0 = st.cost > B ? (double)(st.cost - B) : 0.0;
          double over1 = st.cost + dC > B ? (double)(st.cost + dC - B) : 0.0;
          g -= lamB * (over1 - over0) * invB;
        } else if (st.cost + dC > B)
          continue;
        if (g < T * LOGU[rng.next() >> 52])
          continue;
        if (!prechecked && !feasibleMove(st, p))
          continue;
        applyMove(st, p);
        st.cost += dC;
        st.G += dG;
        st.E += dE;
        invQG = 1.0 / max(1e-12, Qsum + st.G);
        if (st.cost <= B) {
          double f = objective(st.G, st.cost, st.E);
          if (f > bestF + 1e-13) {
            bestF = f;
            best = st.perm;
          }
        }
      }
    }
    // temperature swaps between neighbours (cost above B counts as a penalty
    // here too)
    auto Fpen = [&](const State &st) {
      return objective(st.G, st.cost, st.E) -
             (st.cost > B ? lamB * (double)(st.cost - B) * invB : 0.0);
    };
    for (int r = 0; r + 1 < R; r++) {
      const double Ti = ladder[r] * cool, Tj = ladder[r + 1] * cool;
      const double a =
          (Fpen(rep[r + 1]) - Fpen(rep[r])) * (1.0 / Ti - 1.0 / Tj);
      if (a >= 0 || LOGU[rng.next() >> 52] < a) {
        swap(rep[r], rep[r + 1]);
        swaps++;
      }
    }
    rounds++;
    if ((rounds & 63) == 0)
      for (auto &r : rep)
        r.resyncGE();
  }
  if (getenv("SA_DEBUG"))
    fprintf(stderr, "PT: R %d rounds %lld swaps %lld bestF %.6f\n", R, rounds,
            swaps, bestF);
  return best;
}

// ---------------------------------------------------------------- DP window
// polish Exact reordering of positions [s..s+w-1] by bitmask DP (Held-Karp
// style). Objective inside the window is the first-order change of F:
//   S/(Q+G) - 0.002 R on the w+1 touched edges, minus cost of pairs inside the
//   window / B
// (everything outside the window is unchanged by any reordering of it).
// The DP result is verified with the exact objective before being applied.
static int DPW = 10;
static double DPFRAC = 0.05; // share of the time limit used for polishing
static bool dpWindow(State &st, int s, int w, vector<double> &f,
                     vector<signed char> &par) {
  if (s + w - 1 > n)
    w = n - s + 1;
  if (w < 3)
    return false;
  int e[16], predMask[16];
  for (int c = 0; c < w; c++)
    e[c] = st.perm[s + c];
  for (int c = 0; c < w; c++) {
    predMask[c] = 0;
    for (int q : pred[e[c]]) {
      int pq = st.pos[q];
      if (pq >= s && pq < s + w)
        predMask[c] |= 1 << (pq - s);
    }
  }
  int prv = st.perm[s - 1], nxt = st.perm[s + w];
  double alpha = 1.0 / max(1e-9, Qsum + st.G);
  auto ev = [&](int a, int b) {
    return WGAIN * SS(a, b) * alpha - WRISK * 0.002 * RR(a, b);
  };
  int full = (1 << w) - 1;
  size_t states = (size_t)(full + 1) * w;
  if (f.size() < states) {
    f.resize(states);
    par.resize(states);
  }
  const double NEG = -1e300;
  fill(f.begin(), f.begin() + states, NEG);
  vector<ll> Omask(full + 1, 0);
  for (int mk = 1; mk <= full; mk++) {
    int low = __builtin_ctz(mk);
    Omask[mk] = Omask[mk & (mk - 1)] + O[e[low]];
  }
  for (int c = 0; c < w; c++)
    if (!predMask[c] && Lw[e[c]] <= s && Rw[e[c]] >= s) {
      f[(size_t)(1 << c) * w + c] = ev(prv, e[c]);
      par[(size_t)(1 << c) * w + c] = -1;
    }
  for (int mk = 1; mk < full; mk++) {
    int cnt = __builtin_popcount(mk);
    int p = s + cnt;
    double cO = (double)Omask[mk] * invB;
    for (int l = 0; l < w; l++) {
      double v = f[(size_t)mk * w + l];
      if (v == NEG)
        continue;
      int el = e[l];
      for (int c = 0; c < w; c++) {
        if (mk >> c & 1)
          continue;
        if ((predMask[c] & mk) != predMask[c])
          continue;
        int a = e[c];
        if (Lw[a] > p || Rw[a] < p)
          continue;
        double nv = v + ev(el, a) - WBILL * (double)Pin[a] * cO;
        size_t id = (size_t)(mk | 1 << c) * w + c;
        if (nv > f[id]) {
          f[id] = nv;
          par[id] = (signed char)l;
        }
      }
    }
  }
  int bl = -1;
  double bv = NEG;
  for (int l = 0; l < w; l++) {
    double v = f[(size_t)full * w + l];
    if (v == NEG)
      continue;
    v += ev(e[l], nxt);
    if (v > bv) {
      bv = v;
      bl = l;
    }
  }
  if (bl < 0)
    return false;
  int ord[16];
  int mk = full, l = bl;
  for (int k = w - 1; k >= 0; k--) {
    ord[k] = l;
    int pl = par[(size_t)mk * w + l];
    mk ^= 1 << l;
    l = pl;
  }
  bool same = true;
  for (int k = 0; k < w; k++)
    if (ord[k] != k) {
      same = false;
      break;
    }
  if (same)
    return false;
  // exact delta of the reordering
  ll dC = 0;
  double dG = 0, dE = 0;
  {
    ll so = 0, so2 = 0;
    ll cOld = 0, cNew = 0;
    for (int k = 0; k < w; k++) {
      cOld += Pin[e[k]] * so;
      so += O[e[k]];
    }
    for (int k = 0; k < w; k++) {
      int a = e[ord[k]];
      cNew += Pin[a] * so2;
      so2 += O[a];
    }
    dC = cNew - cOld;
    int pa = prv;
    for (int k = 0; k < w; k++) {
      int a = e[ord[k]];
      dG += SS(pa, a);
      dE += RR(pa, a);
      pa = a;
    }
    dG += SS(pa, nxt);
    dE += RR(pa, nxt);
    pa = prv;
    for (int k = 0; k < w; k++) {
      int a = e[k];
      dG -= SS(pa, a);
      dE -= RR(pa, a);
      pa = a;
    }
    dG -= SS(pa, nxt);
    dE -= RR(pa, nxt);
  }
  if (st.cost + dC > B)
    return false;
  double gain = moveGain(st, 1, dC, dG, dE);
  if (gain <= 1e-12)
    return false;
  for (int k = 0; k < w; k++)
    st.perm[s + k] = e[ord[k]];
  st.refresh(s, s + w - 1);
  st.cost += dC;
  st.G += dG;
  st.E += dE;
  return true;
}
// ----------------------------------------------------------------
// Balas-Simonetti DP Exact search of an exponential neighbourhood of the
// current order: the best permutation in which an agent at reference position a
// still precedes every agent at reference position
// >= a + k (so every agent may move freely inside a sliding window of k).
// State after placing i agents: base b = first unplaced reference position (all
// positions < b are placed), M = which of b+1..b+k-1 are placed, and which
// agent was placed last (offset from b in [-k, k-1]). The placed set is known,
// so the bill of the next agent (Pin * sum of O placed so far) is exact;
// precedence and windows are checked per placement. Objective: first-order F
// (teamwork linearised at the current Q+G) with the bill weighted by lam (lam >
// 1 is used to pull the answer back under the budget). The result is accepted
// only if the exact objective improves and every rule, including the budget,
// holds.
static int BSK = 8;
static vector<double> bsVal;
static vector<int> bsPar;
static ll cntBsRuns = 0, cntBsGain = 0;
static bool bsImprove(State &st, int k, double lam, vector<int> &out) {
  if (k < 2 || n < 3)
    return false;
  k = min(k, n);
  const int MK = 1 << (k - 1), L = 2 * k + 1, NONE = 2 * k;
  const vector<int> &R = st.perm;
  const size_t SZ = (size_t)(n + 2) * MK * L;
  if (bsVal.size() < SZ) {
    bsVal.resize(SZ);
    bsPar.resize(SZ);
  }
  const double NEG = -1e300;
  fill(bsVal.begin(), bsVal.begin() + SZ, NEG);
  auto ID = [&](int b, int M, int li) -> size_t {
    return ((size_t)b * MK + M) * L + li;
  };
  const double ag = WGAIN / max(1e-12, Qsum + st.G), wr = WRISK * 0.002,
               cw = lam * WBILL * invB;
  bsVal[ID(1, 0, NONE)] = 0;
  vector<ll> Omask(MK, 0);
  for (int b = 1; b <= n; b++) {
    for (int M = 1; M < MK; M++) {
      int t = __builtin_ctz(M) + 1;
      Omask[M] = Omask[M & (M - 1)] + (b + t <= n ? O[R[b + t]] : 0);
    }
    for (int M = 0; M < MK; M++) {
      const int p =
          b + __builtin_popcount(M); // position of the next agent placed
      const double Opl = (double)(st.PO[b - 1] + Omask[M]);
      for (int li = 0; li < L; li++) {
        const size_t sid = ID(b, M, li);
        const double v = bsVal[sid];
        if (v == NEG)
          continue;
        const int last = (li == NONE) ? R[0] : R[b + (li - k)];
        for (int t = 0; t < k; t++) {
          const int xi = b + t;
          if (xi > n)
            break;
          if (t > 0 && ((M >> (t - 1)) & 1))
            continue;
          const int a = R[xi];
          if (p < Lw[a] || p > Rw[a])
            continue;
          bool ok = true;
          for (int q : pred[a]) {
            int rq = st.pos[q];
            if (rq < b)
              continue;
            int tq = rq - b;
            if (tq == 0 || tq >= k || !((M >> (tq - 1)) & 1)) {
              ok = false;
              break;
            }
          }
          if (!ok)
            continue;
          const double nv = v + ag * SS(last, a) - wr * RR(last, a) -
                            cw * (double)Pin[a] * Opl;
          int nb, nM, nli;
          if (t == 0) {
            int sft = 1;
            while ((M >> (sft - 1)) & 1)
              sft++;
            nb = b + sft;
            nM = M >> sft;
            nli = k - sft;
          } else {
            nb = b;
            nM = M | (1 << (t - 1));
            nli = k + t;
          }
          const size_t nid = ID(nb, nM, nli);
          if (nv > bsVal[nid]) {
            bsVal[nid] = nv;
            bsPar[nid] = (int)sid;
          }
        }
      }
    }
  }
  // best complete state (all placed: b = n+1, M = 0); closing edge to the
  // sentinel is 0
  size_t bestId = 0;
  double bv = NEG;
  for (int li = 0; li < L; li++) {
    size_t id = ID(n + 1, 0, li);
    if (bsVal[id] > bv) {
      bv = bsVal[id];
      bestId = id;
    }
  }
  if (bv == NEG)
    return false;
  out.assign(n + 2, 0);
  size_t cur = bestId;
  for (int pos = n; pos >= 1; pos--) {
    int b = (int)(cur / ((size_t)MK * L));
    int li = (int)(cur % L);
    out[pos] = R[b + (li - k)];
    cur = (size_t)bsPar[cur];
  }
  return true;
}
// Repeat the DP until it stops improving (or time runs out). Over-budget
// answers are retried with a heavier bill weight.
static void bsPolish(State &st, double tEnd, int k) {
  vector<int> cand;
  while (elapsed() < tEnd) {
    Eval cur = evaluate(st.perm);
    bool improved = false;
    for (double lam = 1.0; lam <= 16.0 && elapsed() < tEnd; lam *= 2) {
      cntBsRuns++;
      if (!bsImprove(st, k, lam, cand))
        break;
      Eval e = evaluate(cand);
      if (e.cost > B)
        continue; // pull the bill down harder and retry
      if (e.ok && e.F > cur.F + 1e-12) {
        st.init(cand);
        improved = true;
        cntBsGain++;
      }
      break;
    }
    if (!improved)
      break;
  }
}

static void dpPolish(State &st, double tEnd) {
  if (n < 4)
    return;
  int w = min(DPW, n);
  vector<double> f;
  vector<signed char> par;
  int step = max(1, w / 2);
  int sweeps = 0, improved = 0;
  while (elapsed() < tEnd) {
    bool any = false;
    for (int s = 1; s <= n - 2 && elapsed() < tEnd; s += step) {
      if (dpWindow(st, s, w, f, par)) {
        any = true;
        improved++;
      }
    }
    sweeps++;
    if (!any)
      break;
  }
  st.resyncGE();
  if (getenv("SA_DEBUG"))
    fprintf(stderr, "dp polish: sweeps %d improvements %d\n", sweeps, improved);
}

// ---------------------------------------------------------------- main
int main(int argc, char **argv) {
  double TL = TLCPU;
  uint64_t seed = 0x9E3779B97F4A7C15ULL;
  vector<char *> pa; // positional args (local experiments only)
  pa.push_back(argv[0]);
  for (int i = 1; i < argc; i++)
    if (!strchr(argv[i], '='))
      pa.push_back(argv[i]);
  int pc = (int)pa.size();
  if (pc > 1)
    TL = atof(pa[1]);
  if (pc > 2)
    seed ^= strtoull(pa[2], nullptr, 10) * 0x2545F4914F6CDD1DULL;
  if (pc > 3)
    T0MUL = atof(pa[3]);
  if (pc > 4)
    TENDMUL = atof(pa[4]);
  if (pc > 5)
    GUIDED = atoi(pa[5]);
  if (pc > 6)
    KC = atoi(pa[6]);
  if (pc > 7)
    BLOCKMAX = atoi(pa[7]);
  if (pc > 8)
    GSCAN = atoi(pa[8]);
  if (pc > 9)
    KSCAN = atoi(pa[9]);
  if (pc > 10)
    SOFT = atoi(pa[10]);
  if (pc > 11)
    LAM0MUL = atof(pa[11]);
  if (pc > 12)
    LAM1MUL = atof(pa[12]);
  if (pc > 13)
    DPW = atoi(pa[13]);
  if (pc > 14)
    DPFRAC = atof(pa[14]);
  for (int i = 1; i < argc; i++) { // key=value overrides for local experiments
    string a = argv[i];
    size_t eq = a.find('=');
    if (eq == string::npos)
      continue;
    string k = a.substr(0, eq);
    double v = atof(a.c_str() + eq + 1);
    if (k == "TL")
      TL = v;
    else if (k == "seed")
      seed = 0x9E3779B97F4A7C15ULL ^ (uint64_t)v * 0x2545F4914F6CDD1DULL;
    else if (k == "wg")
      WGAIN = v;
    else if (k == "wr")
      WRISK = v;
    else if (k == "wb")
      WBILL = v;
    else if (k == "dpfrac")
      DPFRAC = v;
    else if (k == "guided")
      GUIDED = (int)v;
    else if (k == "pbi")
      PBI = (int)v;
    else if (k == "t0")
      T0MUL = v;
    else if (k == "softb")
      SOFTB = v;
    else if (k == "lamb1")
      LAMB1 = v;
    else if (k == "t1")
      TENDMUL = v;
    else if (k == "kc")
      KC = (int)v;
    else if (k == "dpw")
      DPW = (int)v;
    else if (k == "bsk")
      BSK = (int)v;
    else if (k == "mins")
      MIX_INS = (int)v;
    else if (k == "pgb")
      PGB = (int)v;
    else if (k == "restarts")
      RESTARTS = (int)v;
    else if (k == "reheat")
      REHEAT = v;
    else if (k == "al")
      ALAG = (int)v;
    else if (k == "ptr")
      PT_R = (int)v;
    else if (k == "ptgt")
      PTGT = (int)v;
    else if (k == "pch")
      CHAIN_PCT = (int)v;
    else if (k == "relabel")
      RELABEL = (int)v;
    else if (k == "chk")
      CHECK_MASK = (ll)v;
    else if (k == "pbiramp")
      PBI_RAMP = (int)v;
    else if (k == "pbi0")
      PBI0 = (int)v;
    else if (k == "pbi1")
      PBI1 = (int)v;
    else if (k == "farramp")
      FAR_RAMP = (int)v;
    else if (k == "far0")
      FAR0 = v;
    else if (k == "far1")
      FAR1 = v;
    else if (k == "chd")
      CH_DEPTH = (int)v;
    else if (k == "ptsweep")
      PT_SWEEP = (int)v;
    else if (k == "ptlow")
      PT_LOW = v;
    else if (k == "pthigh")
      PT_HIGH = v;
    else if (k == "ptcool")
      PT_COOL = v;
    else if (k == "allam")
      AL_LAM0 = v;
    else if (k == "almu")
      AL_MU0 = v;
    else if (k == "stag")
      STAG = v;
    else if (k == "rauto")
      RESTART_AUTO = (int)v;
    else if (k == "rnmax")
      RESTART_NMAX = (int)v;
    else if (k == "rscale")
      RESTART_SCALE = (int)v;
    else if (k == "mor")
      MIX_OR = (int)v;
    else if (k == "msw")
      MIX_SW = (int)v;
    else if (k == "bid")
      BID = (int)v;
  }

  if (TL != TLCPU) {
    TLWALL = TL * (TLWALL / TLCPU);
    TLCPU = TL;
  }
  bool userSchedule = false;
  for (int i = 1; i < argc; i++)
    if (!strncmp(argv[i], "t0=", 3) || !strncmp(argv[i], "t1=", 3))
      userSchedule = true;
  if (getenv("TLWALL"))
    TLWALL = atof(getenv("TLWALL"));
  initLogTable();
  readAll();
  n = (int)readLL();
  L0 = readLL();
  B = readLL();
  W = n + 1;
  invB = 1.0 / (double)B;
  O.assign(n + 1, 0);
  Pin.assign(n + 1, 0);
  Pout.assign(n + 1, 0);
  Qsum = 0;
  for (int i = 1; i <= n; i++) {
    Qsum += readReal();
    O[i] = readLL();
    Pin[i] = readLL();
    Pout[i] = readLL();
  }
  SRm.assign((size_t)W * W, SRPair{0.f, 0.f});
  for (int i = 1; i <= n; i++)
    for (int j = 1; j <= n; j++)
      SRm[i * W + j].s = (float)readReal();
  for (int i = 1; i <= n; i++)
    for (int j = 1; j <= n; j++)
      SRm[i * W + j].r = (float)readReal();
  int M = (int)readLL();
  succ.assign(n + 1, {});
  pred.assign(n + 1, {});
  for (int e = 0; e < M; e++) {
    int u = (int)readLL(), v = (int)readLL();
    succ[u].push_back(v);
    pred[v].push_back(u);
  }
  L0w.assign(n + 1, 1);
  R0w.assign(n + 1, n);
  for (int i = 1; i <= n; i++) {
    L0w[i] = (int)readLL();
    R0w[i] = (int)readLL();
  }
  Lw = L0w;
  Rw = R0w;

  // Relabel agents by Smith ratio so that agents adjacent in good orders have
  // nearby ids: the S/R lookups then cluster near the matrix diagonal (cache
  // locality). Output maps back.
  vector<int> origId(n + 1);
  iota(origId.begin(), origId.end(), 0);
  if (RELABEL && n > 9) {
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    stable_sort(ord.begin(), ord.end(),
                [&](int a, int b) { return O[a] * Pin[b] < O[b] * Pin[a]; });
    vector<int> newId(n + 1, 0);
    for (int k = 0; k < n; k++) {
      newId[ord[k]] = k + 1;
      origId[k + 1] = ord[k];
    }
    auto permuteLL = [&](vector<ll> &v) {
      vector<ll> w(v.size());
      for (int a = 1; a <= n; a++)
        w[newId[a]] = v[a];
      v.swap(w);
    };
    auto permuteI = [&](vector<int> &v) {
      vector<int> w(v.size());
      for (int a = 1; a <= n; a++)
        w[newId[a]] = v[a];
      v.swap(w);
    };
    permuteLL(O);
    permuteLL(Pin);
    permuteLL(Pout);
    permuteI(L0w);
    permuteI(R0w);
    permuteI(Lw);
    permuteI(Rw);
    vector<vector<int>> s2(n + 1), p2(n + 1);
    for (int u = 1; u <= n; u++) {
      for (int v : succ[u]) {
        s2[newId[u]].push_back(newId[v]);
        p2[newId[v]].push_back(newId[u]);
      }
    }
    succ.swap(s2);
    pred.swap(p2);
    vector<SRPair> m2((size_t)W * W, SRPair{0.f, 0.f});
    for (int i = 1; i <= n; i++)
      for (int j = 1; j <= n; j++)
        m2[(size_t)newId[i] * W + newId[j]] = SRm[(size_t)i * W + j];
    SRm.swap(m2);
  }
  auto print = [&](const vector<int> &perm) {
    string s;
    s.reserve(n * 4);
    for (int k = 1; k <= n; k++) {
      s += to_string(origId[perm[k]]);
      s += (k == n ? '\n' : ' ');
    }
    fwrite(s.data(), 1, s.size(), stdout);
  };

  if (n == 1) {
    puts("1");
    return 0;
  }
  // Tiny instances: the wider v3 schedule plus restarts (judge detective D2
  // found the better order on test #20 this way; the narrow schedule kept
  // missing it).
  if (n <= RESTART_NMAX && !userSchedule) {
    T0MUL = 0.6;
    TENDMUL = 0.006;
  }
  tightenWindows();
  buildCandidates();

  if (n <= 9) {
    vector<int> b = bruteForce();
    if (!b.empty()) {
      print(b);
      return 0;
    }
  }

  byL.resize(n);
  iota(byL.begin(), byL.end(), 1);
  sort(byL.begin(), byL.end(), [&](int a, int b) { return Lw[a] < Lw[b]; });

  // several greedy starts; keep the one with best F (valid ones first)
  double scaleG = 1.0 / max(1.0, Qsum + 60.0 * (n - 1));
  vector<vector<int>> starts;
  starts.push_back(
      greedyBuild([&](int a, int b, int) { // pure cost ratio (Smith's rule)
        ll lhs = O[a] * Pin[b], rhs = O[b] * Pin[a];
        if (lhs != rhs)
          return lhs < rhs;
        return Rw[a] < Rw[b];
      }));
  // edge-greedy (nearest neighbour on S/(Q+G) - 0.002R), optionally blended
  // with cost ratio rank
  vector<int> ratioRank(n + 1);
  {
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(),
         [&](int a, int b) { return O[a] * Pin[b] < O[b] * Pin[a]; });
    for (int k = 0; k < n; k++)
      ratioRank[ord[k]] = k;
  }
  for (double beta : {0.0, 0.3, 1.0}) {
    starts.push_back(greedyBuild([&](int a, int b, int prev) {
      double va =
          (prev ? WGAIN * SS(prev, a) * scaleG - WRISK * 0.002 * RR(prev, a)
                : 0) -
          WBILL * beta * 0.002 * ratioRank[a] / n * 10;
      double vb =
          (prev ? WGAIN * SS(prev, b) * scaleG - WRISK * 0.002 * RR(prev, b)
                : 0) -
          WBILL * beta * 0.002 * ratioRank[b] / n * 10;
      if (va != vb)
        return va > vb;
      return Rw[a] < Rw[b];
    }));
  }
  vector<int> start = starts[0];
  {
    double bf = -1e300;
    bool bok = false;
    for (auto &c : starts) {
      Eval e = evaluate(c);
      bool better = (e.ok && !bok) || (e.ok == bok && e.F > bf);
      if (getenv("SA_DEBUG"))
        fprintf(stderr, "start cand ok %d F %.6f cost/B %.3f G %.1f E %.2f\n",
                (int)e.ok, e.F, (double)e.cost * invB, e.G, e.E);
      if (better) {
        bf = e.F;
        bok = e.ok;
        start = c;
      }
    }
  }

  if (getenv("START_FILE")) {
    FILE *f = fopen(getenv("START_FILE"), "r");
    for (int k = 1; k <= n; k++)
      if (fscanf(f, "%d", &start[k]) != 1)
        break;
    fclose(f);
  }
  Rng rng(seed);
  State st;
  st.init(start);
  vector<int> fallback = start;

  if (st.cost > B) {
    vector<int> fixed = anneal(st, 0, TL * 0.4, rng, 0);
    st.init(fixed);
    fallback = fixed;
  }

  Eval e0 = evaluate(st.perm);
  // Small instances converge long before the time limit: split the time into
  // independent runs from the same start (different random streams) and keep
  // the best.
  int runs = RESTARTS;
  if (RESTART_AUTO && n <= RESTART_NMAX)
    runs = max(runs, min(8, max(2, RESTART_SCALE / max(1, n))));
  vector<int> best = start;
  {
    double bestF = e0.ok ? e0.F : -1e300;
    vector<int> startPerm = st.perm;
    double t0 = elapsed(), tSA = TL * (1.0 - DPFRAC);
    for (int r = 0; r < runs; r++) {
      double tEndRun = t0 + (tSA - t0) * (r + 1) / runs;
      if (r > 0)
        st.init(startPerm);
      vector<int> cand =
          (PT_R >= 2) ? ptAnneal(st.perm, tEndRun, rng, e0.ok ? e0.F : -1e300)
                      : anneal(st, 1, tEndRun, rng, e0.ok ? e0.F : -1e300);
      Eval ec = evaluate(cand);
      if (ec.ok && ec.F > bestF) {
        bestF = ec.F;
        best = cand;
      }
    }
    if (!evaluate(best).ok)
      best = st.perm;
  }
  if (DPFRAC > 0) {
    State pst;
    pst.init(best);
    Eval before = evaluate(best);
    if (BSK >= 2)
      bsPolish(pst, TL * (1.0 - DPFRAC * 0.3), BSK);
    Eval afterBs = evaluate(pst.perm);
    dpPolish(pst, TL);
    Eval ep = evaluate(pst.perm);
    if (getenv("SA_DEBUG"))
      fprintf(
          stderr,
          "polish: F %.6f -> BS %.6f (runs %lld gains %lld) -> DPwin %.6f\n",
          before.F, afterBs.F, cntBsRuns, cntBsGain, ep.F);
    if (ep.ok && ep.F > before.F)
      best = pst.perm;
  }
  Eval eb = evaluate(best);
  if (!eb.ok) {
    Eval ef = evaluate(fallback, true);
    best = fallback;
    (void)ef;
  }
  if (getenv("SA_DEBUG")) {
    Eval ef = evaluate(best);
    fprintf(stderr,
            "start F %.6f final F %.6f ok %d cost %lld/%lld G %.2f E %.3f\n",
            e0.F, ef.F, (int)ef.ok, ef.cost, B, ef.G, ef.E);
  }
  print(best);
  return 0;
}
