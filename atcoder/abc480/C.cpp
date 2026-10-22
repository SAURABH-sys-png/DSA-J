#include <bits/stdc++.h>
using namespace std;

long long mini_push(long long st, long long end, long long K){
  if(end <= st) return 0;
  return (end - st + K - 1) / K;
}

vector<pair<long long,long long>> club(vector<pair<long long,long long>> r){
  sort(r.begin(), r.end());
  vector<pair<long long,long long>> ans;
  if(r.empty()) return ans;
  long long st = r[0].first, en = r[0].second;
  for(size_t i = 1; i < r.size(); i++){
    if(en < r[i].first){
      ans.push_back({st, en});
      st = r[i].first; en = r[i].second;
    } else {
      en = max(en, r[i].second);
    }
  }
  ans.push_back({st, en});
  return ans;
}



int main(){
  long long N, K, T;
  cin >> N >> K >> T;
  vector<pair<long long,long long>> r(N);
  for(auto &p : r){ long long x; cin >> x; p = {x, x + K}; }

  auto c = club(r);
  long long ans = 0, cur = 0;           // check: 0 or 1?
  for(auto &p : c){
    if(p.first >= T) break;             // range starts at/after T: final line counts cur -> T
    ans += mini_push(cur, p.first, K);  // gap before this range
    cur = p.second;
    if(cur >= T) break;                 // covered up to T or beyond: final line adds 0
  }
  ans += mini_push(cur, T, K);          // final gap to T (0 if cur >= T)
  cout << ans << '\n';
}
