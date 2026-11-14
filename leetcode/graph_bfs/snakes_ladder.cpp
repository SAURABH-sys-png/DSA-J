#include <bits/stdc++.h>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
  int snakesAndLadders(vector<vector<int>> &board) {
    // converting the given matrix into the desired m=format
    // a linear array from index 0 to
    int n = board.size();
    vector<int> arr(2 * n, 0);
    // converting to linear array from the given matrix
    int st = 1;
    int itr = 0;
    for (int i = n - 1; i >= 0; i--) {
      if (i % 2 == 0) {
        for (int j = 0; j < n; j++) {
          if (board[i][j] == -1)
            arr[itr++] = st++;
          else
            arr[itr++] = board[i][j];
        }
      } else {
        for (int j = n - 1; j >= 0; j--) {
          if (board[i][j] == -1)
            arr[itr++] = st++;
          else
            arr[itr++] = board[i][j];
        }
      }
    }

    vector<vector<int>> adj(n + 1);
    // now we have the complete matrix anyways
    // now adjancy matrix  out of it
    for (int i = 0; i < (2 * n) - 1; i++) {
      int it = min((2 * n) - 1, i + 6);
      for (int j = i + 1; j <= it; j++) {
        adj[i + 1].push_back(arr[j]);
      }
    }

    // a simple bfs over all the values
    vector<int> dis(n + 1, 0);
    vector<bool> vis(n + 1, 0);
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    while (!q.empty()) {
      int sz = q.size();
      int tp = q.front();
      q.pop();
      for (auto u : adj[tp]) {
        if (vis[u])
          continue;
        dis[u] = dis[tp] + 1;
        vis[u] = 1;
        q.push(u);
      }
    }

    if (dis[n] == 0)
      return -1;
    return dis[n];
  }
};

int main() { return 0; }
