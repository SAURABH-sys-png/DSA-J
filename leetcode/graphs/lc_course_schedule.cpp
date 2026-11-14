#include <bits/stdc++.h>
using namespace std;

//code implementation
bool dfs(int s,unordered_map<int,int>&mp,vector<bool>&vis){
  if(vis[mp[s]]){
    vis[s] =1;return 1;
  }
  return dfs(mp[s],mp,vis);
}
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
      unordered_map<int,int> adj;
      for(auto& row : prerequisites)adj[row[0]] = row[1];
      

      return dfs(0,mp,vis);
    }
};




int main(){


  return 0;
}
