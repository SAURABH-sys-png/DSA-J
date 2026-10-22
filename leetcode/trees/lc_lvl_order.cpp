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
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if(!root)return ans;
        queue <TreeNode*> q;

        q.push(root);


        while(!q.empty()){
          int sz = q.size();
          TreeNode* nd = q.front();q.pop();

          vector<int> tmp;
          
          for(int i = 0;i<sz;i++){
            tmp.push_back(root->val);
            if(nd->left) q.push(q->left);
            if(nd->right) q.push(q->right);
          }
          ans.push_back(tmp);
        }

        return ans;
    }
};
int main(){
  return 0;
}
