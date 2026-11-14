#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<long long> arr(n);
    for (auto& x : arr) cin >> x;

    vector<int> pm(n + 1, 0);
    unordered_map<int, vector<int>> mp;
    mp[0].push_back(0);

    for (int idx = 0; idx < n; idx++) {
        pm[idx + 1] = (int)((((pm[idx] + arr[idx]) % k) + k) % k);
        mp[pm[idx + 1]].push_back(idx + 1);
    }

    long long ans = 0;
    for (auto& [key, v] : mp) {
        size_t p = 0;
        for (size_t j = 0; j < v.size(); j++) {
            while (p < j && v[j] - v[p] >= k + 1) p++;
            ans += p;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
