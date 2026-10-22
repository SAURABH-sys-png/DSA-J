#include <bits/stdc++.h>

using namespace std;


  struct TreeNode {
      int val;
      TreeNode *left;
      TreeNode *right;
      TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
      TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
  };
 
class Solution {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        queue<TreeNode*> q;q.insert(root);
        while(!q.empty()){
          size_t sz = q.size();
          
          vector<int> row;
          for(size_t i = 0;i<sz;i++){
              TreeNode* nd = q.front();q.pop();
              int num = nd->val;
              row.push_back(num);
              if(nd->right)q.insert(nd->right);
              if(nd->left)q.insert(nd->left);
          }
          ans.push_back(row);
        }

        bool ft = 0;
        for(auto& row : ans){
          if(ft&1)reverse(row.begin(),row.end());

          ft = (ft&1)?0:1;
        }

        return ans;
    }
};

int main(){
  return 0;
}
