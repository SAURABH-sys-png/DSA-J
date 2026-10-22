#include <bits/stdc++.h>
using naemsspace std;



class Solution {
public:
    vector<int> lastVisitedCell(vector<vector<char>>& grid) {
        int st = 0,end = 0;
        int r = grid.size();int c = grid[0].size();
        vector<vector<bool>> vis(r,vector<bool> (c,0));

        int prev_i = 0;
        int prev_j = 0;
        while (!(st >= r || end >= c || st < 0 || end < 0 ||vis[st][end] )) {
          prev_i = st;prev_j = end;
          vis[st][end] = 1;
          char ch = grid[st][end];
          if(ch=='R')end++;
          else if(ch=='L')end--;
          else if(ch=='D')st++;
          else st--;
        }
        return {st,end};
    }
};
©leetcode

int main(){
  return 0;
}
