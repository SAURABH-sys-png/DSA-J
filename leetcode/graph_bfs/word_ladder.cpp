#include <bits/stdc++.h>
#include <iterator>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
using namespace std;

class Solution {
public:
  bool is_reachable(string src, string des) {
    for (int i = 0; i < (int)src.size(); i++) {
      if (src[i] != des[i])
        return 0;
    }
    return 1;
  }
  int ladderLength(string beginWord, string endWord, vector<string> &wordList) {
    // ajd
    unordered_map<string, vector<string>> adj_mp;
    unordered_map<string, int> dis;
    unordered_map<string, bool> vis;

    if (is_reachable(beginWord, endWord))
      return 1;
    //
    wordList.push_back(beginWord);
    for (auto &x : wordList) {
      vis[x] = false;
    }
    for (auto &src : wordList) {
      for (auto &des : wordList) {
        if (is_reachable(src, des))
          adj_mp[src].push_back(des);
      }
    }

    queue<string> q;
    q.push(beginWord);
    dis[beginWord] = 0;
    vis[beginWord] = true;
    while (!q.empty()) {
      int sz = (int)q.size();
      string tp = q.front();
      q.pop();

      for (auto &str : adj_mp[tp]) {
        if (vis[str])
          continue;
        vis[str] = 1;
        dis[str] = dis[beginWord] + 1;
        q.push(str);
      }
    }

    if (dis.find(endWord) != dis.end())
      return -1;
    return dis[endWord];
  }
};

int main() { return 0; }
