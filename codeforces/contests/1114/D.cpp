#include <bits/stdc++.h>
using namespace std;

long long cost(const vector<int>& x, const vector<int>& y) {
    long long res = 0;
    for (size_t i = 0; i < x.size(); i++)
        res += abs(x[i] - y[i]) / 2;   // each move shifts by 2
    return res;
}

void solve() {
    int n;
    cin >> n;
    string a, b;
    cin >> a >> b;

    vector<int> a_odd, b_odd, a_even, b_even;
    for (int i = 0; i < n; i++) {
        if (i & 1) {
            if (a[i] == '1') a_odd.push_back(i);
            if (b[i] == '1') b_odd.push_back(i);
        } else {
            if (a[i] == '1') a_even.push_back(i);
            if (b[i] == '1') b_even.push_back(i);
        }
    }

    if (a_odd.size() != b_odd.size() || a_even.size() != b_even.size()) {
        cout << -1 << '\n';
        return;
    }

    long long ans = cost(a_odd, b_odd) + cost(a_even, b_even);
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
