#include <bits/stdc++.h>
using namespace std;




class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};


class Solution {
public:
    Node* dfs(Node* root,unordered_map<Node*,Node*>&mp){
      vector<Node*> res_neighbors;
      Node* clone = new Node(root->val);
      mp[root] = clone;

      for(auto it:root->neighbors){
        if(mp.find(it)!=mp.end()){
          neighbors.push_back(mp[it]);
        }
        else{
          neighbors.push_back(dfs(it,mp));
        }
      }
      clone->neighbors = res_neighbors;
      return clone;
    }
    Node* cloneGraph(Node* node) {
        unordered_map<Node*,Node*> mp;
        if(!node)return nullptr;
        else if(node->neighbors == 0){
          Node* clone = new Node(node->val);
          return clone;
        }

        return dfs(node,mp);
      }
    }
};
