#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll N = 10000;
const ll INF = LLONG_MAX / 4;
const ll A1 = 1429, B1 = 7143;   // optimal first move (worst-case total = 2857 = m)

static inline ll dist(ll x, ll a, ll b) { return min(llabs(x - a), llabs(x - b)); }

// 2-center radius (integer centers) of a sorted, distinct set
ll rad(const vector<ll>& v) {
    int n = v.size();
    if (n <= 2) return 0;
    ll best = INF;
    for (int k = 1; k < n; k++)
        best = min(best, max((v[k - 1] - v[0] + 1) / 2, (v[n - 1] - v[k] + 1) / 2));
    return best;
}

// worst-case cost of playing (a,b) on candidate set T:
// classes of size <=2 cost 0 afterwards, classes of size 3 cost rad()
ll evalMove(const vector<ll>& T, ll a, ll b) {
    vector<pair<ll, ll>> pv;
    for (ll y : T) pv.push_back({dist(y, a, b), y});
    sort(pv.begin(), pv.end());
    ll worst = 0;
    for (size_t i = 0; i < pv.size();) {
        size_t j = i;
        vector<ll> cls;
        while (j < pv.size() && pv[j].first == pv[i].first) cls.push_back(pv[j++].second);
        ll extra;
        if (cls.size() <= 2) extra = 0;
        else if (cls.size() < T.size()) extra = rad(cls);
        else return INF;  // no information gained
        worst = max(worst, pv[i].first + extra);
        i = j;
    }
    return worst;
}

pair<ll, ll> chooseMoveRaw(const vector<ll>& T) {
    if (T.empty()) return {1, 1};
    if (T.size() == 1) return {T[0], T[0]};
    if (T.size() == 2) return {T[0], T[1]};          // both covered -> lose 0
    vector<ll> pos;
    for (ll y : T) for (int d = -2; d <= 2; d++) pos.push_back(y + d);
    for (size_t i = 0; i < T.size(); i++)
        for (size_t j = i + 1; j < T.size(); j++) {
            ll m = (T[i] + T[j]) / 2;
            for (int d = -2; d <= 3; d++) pos.push_back(m + d);
        }
    sort(pos.begin(), pos.end());
    pos.erase(unique(pos.begin(), pos.end()), pos.end());
    ll best = INF; pair<ll, ll> mv = {T[0], T[1]};
    for (size_t i = 0; i < pos.size(); i++)
        for (size_t j = i; j < pos.size(); j++) {
            ll c = evalMove(T, pos[i], pos[j]);
            if (c < best) { best = c; mv = {pos[i], pos[j]}; }
        }
    return mv;
}

map<vector<ll>, pair<ll, ll>> memo;
pair<ll, ll> chooseMove(const vector<ll>& T) {
    if (T.size() <= 2) return chooseMoveRaw(T);
    auto it = memo.find(T);
    if (it != memo.end()) return it->second;
    return memo[T] = chooseMoveRaw(T);
}

vector<ll> firstCandidates(ll p) {
    vector<ll> r;
    for (ll y : {A1 - p, A1 + p, B1 - p, B1 + p})
        if (y >= 1 && y <= N && dist(y, A1, B1) == p) r.push_back(y);
    sort(r.begin(), r.end());
    r.erase(unique(r.begin(), r.end()), r.end());
    return r;
}

vector<ll> filterSet(const vector<ll>& T, ll a, ll b, ll p) {
    vector<ll> r;
    for (ll y : T) if (dist(y, a, b) == p) r.push_back(y);
    return r;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        printf("%lld %lld\n", A1, B1);
        fflush(stdout);
        ll p;
        if (scanf("%lld", &p) != 1 || p < 0) return 0;
        vector<ll> T = firstCandidates(p);
        for (int r = 2; r <= 10; r++) {
            auto [a, b] = chooseMove(T);
            printf("%lld %lld\n", a, b);
            fflush(stdout);
            if (scanf("%lld", &p) != 1 || p < 0) return 0;
            T = filterSet(T, a, b, p);
        }
    }
    return 0;
}
