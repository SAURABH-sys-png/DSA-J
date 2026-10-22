#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int findRoot(int n, vector<vector<int>>& edges, string colors) {
        auto id = [](char c) { return c == 'R' ? 0 : (c == 'B' ? 1 : 2); };

        vector<int> indeg(n, 0), outdeg(n, 0);

        for (auto& e : edges) {
            int u = e[0], v = e[1];
            int cu = id(colors[u]), cv = id(colors[v]);

            if (cu == cv) return -1;              // same color on adjacent depths: impossible

            if ((cu + 1) % 3 == cv) {             // u -> v  (u is parent)
                outdeg[u]++; indeg[v]++;
            } else {                              // v -> u  (v is parent)
                outdeg[v]++; indeg[u]++;
            }
        }

        int root = -1;
        for (int i = 0; i < n; i++) {
            if (outdeg[i] > 2 || indeg[i] > 1) return -1;   // not binary, or two parents
            if (indeg[i] == 0) {
                if (root != -1) return -1;                  // more than one candidate root
                root = i;
            }
        }
        return root;   // for n == 1 this returns 0
    }
};


class Solution {
public:
    int clr(char ch){
      return (c=='R') ? 0 : (c == 'B' 1 : 2);
    }
    int findColoredRoot(vector<vector<int>>& edges, string colors) {
        // if iterating from any node give the depth as the multiple of 3 thats our ans but 10 power 5
        ///bbc rbw tree red black white tree
      vector<int> leftdeg(n,0);
      vector<int> rightdeg(n,0);
      for(auto &e : edges){
        auto [u,v] = e;
        int num_u = clr(colors[u]),num_v = clr(colors[v]);

        if(num_v == num_u) return -1;
        if((num_u + 1)%3 == num_v){
          leftdeg[v]++;rightdeg[u]++;
        }else {
          rightdeg[v]++;leftdeg[u]++;
        }
      }
      int ans = -1;
      for(int i = 0i<n;i++){
        if(rightdeg[i] > 2 || leftdeg[i] >1)return -1;
        if(leftdeg[i] == 0){
          if(root!=-1)return -1;
          root = i;
        }
      }
      return root;
    }
};©leetcode
