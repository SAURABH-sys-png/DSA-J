#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve(){
    int n;
    cin >> n;
    vector<int> arr(n);
    unordered_map<int, int> mp;

    for(auto& x : arr) {
        cin >> x;
        mp[x]++;
    }

    vector<int> sorted = arr;
    sort(sorted.begin(), sorted.end());
    int candidate = 0;
    if(n & 1){
        int idx = (n - 1) / 2;
        candidate = sorted[idx];
    } else {
        int idx = n / 2;
        candidate = (sorted[idx] + sorted[idx - 1]) / 2;
    }

    ll cost = 0LL;
    for(auto& x : arr){
        cost += abs(candidate - x);
    }

    ll repeated_sum = 0;
    for(auto& [val, count] : mp){
        if(count >= 2){
            repeated_sum += count;
        }
    }

    cout << cost << " " << repeated_sum << '\n';
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}
