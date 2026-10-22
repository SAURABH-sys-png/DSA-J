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
    vector<int> arr;
    void populate_inorder(TreeNode* &root){
      if(!root)return;
      
      populate_inorder(root->left);
      arr.push_back(root->val);
      populate_inorder(root->right);
      return;
    }
    bool isValidBST(TreeNode* root) {
      populate_inorder(root);
      vector<int> srted = arr;
      sort(arr.begin(),arr.end());
      arr.erase(std::unique(arr.begin(),arr.end()),arr.end);
      return arr==srted;
    }
};

int main(){
  return 0;
}
