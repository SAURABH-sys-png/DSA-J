#include <bits/stdc++.h>
using namespace std;

// fixed 
class Solution {
public:
    //unordered_map<string,int> naming;
    //unordered_map<pair<int,int>,double> weights;
    //vector<vector<int>> adj;
double dfs(int u,int end,vector<vector<int>>&adj,map<pair<int,int>,double>&mp,vector<bool>&vis){
if(u==end)return 1.0;
vis[u] = 1;
for(int i : adj[u]){                      // FIX: iterate neighbours of u (adj is a list, not a matrix)
if(!vis[i]){
double sub = dfs(i,end,adj,mp,vis);
if(sub != -1.0){
return mp[{u,i}]*sub;
          }
        }
      }
return -1.0;
    }
vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
      map<string,int> naming;int naming_idx = 0;
for(auto& row:equations){
        string ft = row[0];string ed = row[1];
if(naming.find(ft)==naming.end()){naming[ft] = naming_idx;naming_idx++;}
if(naming.find(ed)==naming.end()){naming[ed] = naming_idx;naming_idx++;}
      }
      // naming of each thing is done nicely

      map<pair<int,int>,double> weights;
for(int i = 0;i<(int)equations.size();i++){
int one = naming[equations[i][0]];int two = naming[equations[i][1]];
        pair<int,int> tmp = {one,two};pair<int,int> tmp_op = {two,one};
weights[tmp] = values[i];weights[tmp_op] = (double)1/values[i];
      }
      //weights done nicely only 1/wights under doubt
      vector<vector<int>> adj(naming_idx+1);
for(auto& row : equations){
int one = naming[row[0]];int two = naming[row[1]];
adj[one].push_back(two);adj[two].push_back(one);
      }


      // now adjancy matrix also done nicely 
      // dfs over the complete adj as perqueries
size_t itr = queries.size();


      vector<double> ans;
for(size_t idx = 0;idx<itr;idx++){
if(naming.find(queries[idx][0])==naming.end() || naming.find(queries[idx][1])==naming.end()){   // FIX: unknown variable
ans.push_back(-1.0);
continue;
        }
      vector<bool>vis(naming_idx+1,0);    // FIX: fresh visited per query (moved inside loop)
int st_nd = naming[queries[idx][0]];int end_nd = naming[queries[idx][1]];
ans.push_back(dfs(st_nd,end_nd,adj,weights,vis));
      }

return ans;
    }
};

int main(){
  return 0;
}
