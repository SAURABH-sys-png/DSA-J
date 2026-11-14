#include <bits/stdc++.h>
#include <climits>
#include <queue>
#include <string>
#include <unordered_map>
using namespace std;

bool diff_by_one(string &s1, string &s2) {
  int diff = 0;
  for (int i = 0; i < 8; i++) {
    if (s1[i] == s2[i])
      continue;
    diff++;
  }
  return diff == 1;
}
class Solution {
public:
  int minMutation(string startGene, string endGene, vector<string> &bank) {
    // make a bfs over all the string
    // adj matrix is to be prepared
    unordered_map<string, bool> vis;
    unordered_map<string, int> dis;
    vis[startGene] = true;
    dis[startGene] = 0;
    vis[endGene] = false;
    dis[endGene] = INT_MAX;
    bool has_end = false;
    unordered_map<string, vector<string>> adj_mp;
    for (auto &str : bank) {
      vis[str] = false;
      dis[str] = INT_MAX;
      if (str == endGene)
        has_end = 1;
      for (auto &x : bank) {
        if (diff_by_one(str, x)) {
          adj_mp[str].push_back(x);
        }
      }
    }

    if (!has_end) {
      return -1;
    }

    // now we do bfs over it
    if (diff_by_one(startGene, endGene))
      return 1;
    for (auto &x : bank) {
      if (diff_by_one(startGene, x)) {
        adj_mp[startGene].push_back(x);
      }
    }

    // above was the adj matrix preparation
    dis[startGene] = 0;
    queue<string> q;
    q.push(startGene);
    while (!q.empty()) {
      int sz = q.size();

      for (int i = 0; i < sz; i++) {
        string tp = q.front();
        q.pop();
        vis[tp] = true;
        for (auto &x : adj_mp[tp]) {
          if (vis[x])
            continue;
          dis[x] = dis[tp] + 1;
          vis[x] = 1;
          q.push(x);
        }
      }
    }

    if (dis[endGene] == INT_MAX)
      return -1;
    return dis[endGene];
  }
};

int main() { return 0; }
