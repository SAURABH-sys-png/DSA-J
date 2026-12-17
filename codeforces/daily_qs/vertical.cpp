#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void dfs(vector<vector<int>> &adj, vector<bool> &vis,
         vector<vector<int>> &traversal, vector<int> &abhi_tak, int curr) {
  vis[curr] = true;
  if (adj[curr].empty()) { // leaf: store root->leaf path
    traversal.push_back(abhi_tak);
    return;
  }
  for (auto &x : adj[curr]) {
    if (vis[x])
      continue;
    abhi_tak.push_back(x);
    dfs(adj, vis, traversal, abhi_tak, x);
    abhi_tak.pop_back();
  }
}

vector<vector<int>> fix(vector<vector<int>> &ans, int sz) {
  sort(ans.begin(), ans.end(), [](const vector<int> &a, const vector<int> &b) {
    return a.size() > b.size();
  });
  vector<bool> vis(sz + 1, false);
  vector<vector<int>> res;
  for (auto &r : ans) {
    vector<int> tmp;
    for (int x : r) {
      if (vis[x])
        continue;
      vis[x] = true;
      tmp.push_back(x);
    }
    res.push_back(tmp);
  }
  return res;
}

vector<vector<int>> solve(int root, vector<vector<int>> &adj, int sz) {
  vector<vector<int>> traversal;
  vector<bool> vis(sz + 1, false);
  vector<int> tmp = {root}; // path starts at the root
  dfs(adj, vis, traversal, tmp, root);
  return fix(traversal, sz);
}

void printres(vector<vector<int>> &a) {
  cout << a.size() << '\n';
  for (const auto &r : a) {
    cout << r.size() << '\n';
    for (size_t i = 0; i < r.size(); ++i) {
      if (i > 0)
        cout << ' ';
      cout << r[i];
    }
    cout << '\n';
  }
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    int root = 1;
    for (int i = 1; i <= n; i++) {
      int p;
      cin >> p;
      if (p == i)
        root = i; // root: don't add self-loop
      else
        adj[p].push_back(i);
    }
    vector<vector<int>> ans = solve(root, adj, n);
    printres(ans);
    cout << '\n'; // blank line between test cases
  }
}
