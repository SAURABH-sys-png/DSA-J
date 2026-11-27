#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    cin >> n >> m;
    vector<string> s(n);
    for(auto &x : s) cin >> x;

    int f = -1, d = -1;

    for(int i = 0; i < n; i++){
        bool all = true;
        for(int j = 0; j < m; j++) if(s[i][j] != 'x') all = false;
        if(all) f = i + 1;
    }

    for(int j = 0; j < m; j++){
        bool all = true;
        for(int i = 0; i < n; i++) if(s[i][j] != 'x') all = false;
        if(all) d = j + 1;
    }

    cout << "Faucet " << f << " Drain " << d << endl;
    return 0;
}