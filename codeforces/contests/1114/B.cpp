#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        int k = 1;
        for (int i = 1; i < n; i++)
            if (s[i] != s[i - 1]) k++;

        int gain = 0;
        for (int i = 1; i + 1 < n; i++) {
            if (s[i] != s[i - 1] && s[i] != s[i + 1]) {
                gain = max(gain, s[i - 1] == s[i + 1] ? 2 : 1);
            }
        }
        cout << k - gain << '\n';
    }
}
