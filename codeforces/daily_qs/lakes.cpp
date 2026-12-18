#include <bits/stdc++.h>
#include <climits>
#include <cstddef>
#include <ios>
#include <vector>
using namespace std;
using ll = long long;

int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

struct Node {
  int r, c;
  Node(int row, int col) : r(row), c(col) {}
};

ll bfs(vector<vector<int>> &mat, vector<vector<bool>> &vis, int r, int c) {
  if (vis[r][c] || mat[r][c] == 0)
    return 0;
  ll ans = 0LL;
  queue<Node *> q;
  Node *tp = new Node(r, c);
  vis[tp->r][tp->c] = 1;
  q.push(tp);
  vis[r][c] = 1;
  while (!q.empty()) {
    Node *top = q.front();
    ans += mat[top->r][top->c];
    q.pop();
    for (int i = 0; i < 4; i++) {
      int nr = top->r + dx[i];
      int nc = top->c + dy[i];
      Node *nxt = new Node(nr, nc);
      if (((nr >= 0 && nr <= mat.size() - 1) &&
           (nc >= 0 && nc <= mat[0].size() - 1)) &&
          (!vis[nr][nc] && mat[nr][nc] != 0)) {
        vis[nr][nc] = 1;
        q.push(nxt);
      }
    }
    delete top;
  }
  return ans;
}

ll gt(ll a, ll b) { return (a > b) ? a : b; }
int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> mat(n, vector<int>(m));
    for (auto &row : mat) {
      for (auto &cell : row)
        cin >> cell;
    }
    vector<vector<bool>> vis(n, vector<bool>(m, false));
    ll ans = LLONG_MIN;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
        ll tmp = bfs(mat, vis, i, j);
        ans = gt(ans, tmp);
      }
    }

    cout << ans << endl;
  }
  return 0;
}
