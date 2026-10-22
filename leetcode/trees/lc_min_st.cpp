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
 
using u32 = unsigned int;
class Solution {
public:
    vetor<u32> arr;
    void populate(TreeNode* root){
        queue<TreeNode*> q;
        q.push(root);
        if(!root)return;
        while(!q.empty()){
          size_t n = q.size();

          for(size_t idx =0;idx<n;idx++){
            TreeNode* nd = q.front();q.pop();
            u32 num = (u32)nd->val;
            arr.push_back(num);
            if(nd->left)q.push(nd->left);
            if(nd->right)q.push(nd->right);
          }
        }
        return;
    }
    int getMinimumDifference(TreeNode* root) {
        sort(arr.begin(),arr.end());
        int mini = INT_MAX;

        for(size_t idx = 0;idx<arr.size()-1;idx++)mini = min(arr[i+1]-arr[i],mini);

        return mini;
    }
};

int main(){
  return 0;
}
