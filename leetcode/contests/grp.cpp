#include <bits/stdc++.h>
#include <vector>
using namespace std;
#define ll long long

// red -> 1
// blue -> 0

bool is_same_clr(int nd1, int nd2, string &colors) {
  return colors[nd1] == colors[nd2];
}

ll individ(int nd, pmr::vector<vector<int>> &adj, pmr::vector<ll> &subtrees) {
  for (auto &x : adj[nd]) {
    subtrees[x] += individ(x, adj, subtrees);
    subtrees[nd] += subtrees[x];
  }
  return subtrees[nd];
}

ll cost(int nd, pmr::vector<ll> &costs, vector<vector<int>> &adj,
        string &colors) {
  for (auto &node : adj[nd]) {
    ll cst = cost(node, costs, adj, colors);
    if (is_same_clr(nd, node, colors)) {
      costs[nd] += costs[node];
    }
  }
  return costs[nd];
}

class Solution {
public:
  ll minCost(int n, string colors, vector<vector<int>> &edges) {
    vector<vector<int>> adj(n);
    // preparationf of each values cost
    vector<bool> vis(n, 0);
    queue<int> q;
    q.push(0);

    for (auto &edge : edges) {
      int u = edge[0], v = edge[1];
      adj[u].push_back(v);
    }

    vector<ll> indi_cost(n, 1);
    ll tmp = individ(0, adj, indi_cost);
    pmr::vector<ll> grp_cost = indi_cost;
  }
};

int main() { return 0; }
