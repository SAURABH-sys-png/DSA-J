#include <bits/stdc++.h>
using namespace std;



class Solution {
public:
    bool dfs(int s, vector<vector<int>>& adj, vector<int>& vis,
             vector<int>& pathVis, vector<int>& res) {

        if (pathVis[s])
            return false;

        if (vis[s])
            return true;

        vis[s] = 1;
        pathVis[s] = 1;

        for (auto& x : adj[s]) {
            if (!dfs(x, adj, vis, pathVis, res))
                return false;
        }

        pathVis[s] = 0;

        res.push_back(s);

        return true;
    }

    vector<int> findOrder(int n, vector<vector<int>>& prerequisites) {

        vector<vector<int>> adj(n);

        vector<int> vis(n, 0);
        vector<int> pathVis(n, 0);

        set<int> parent;
        set<int> req;

        for (auto& row : prerequisites) {
            adj[row[1]].push_back(row[0]);

            parent.insert(row[0]);
            req.insert(row[1]);
        }

        vector<int> res;
        for (int i = 0; i < n; i++) {

            if (!parent.contains(i)) {

                if (!dfs(i, adj, vis, pathVis, res)) {
                    return {};
                }
            }
        }
        if (res.size() != n)
            return {};

        reverse(res.begin(), res.end());

        return res;
    }
};

int main(){
  return 0;
}
