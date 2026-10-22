#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n, k;
    cin >> n >> k;

    vector<int> arr(n);
    for(auto &x : arr) cin >> x;

    vector<long long> prefSum(n + 1, 0);
    for(int i = 1; i <= n; i++)
        prefSum[i] = prefSum[i-1] + arr[i-1];

    int ans = 0;
    for(int i = 1; i < n - k + 1; i++){
        for(int j = i + k - 2; j <= n; j++){
            long long diff = prefSum[j] - prefSum[i-1];
            if(diff % k == 0) ans++;
        }
    }

    cout << ans << '\n';
}

int main(){
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}
