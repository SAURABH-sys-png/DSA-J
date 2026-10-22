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
    void populate(TreeNode* &root){
      queue<TreeNode*> q;
      q.push(root);


      while(!q.empty()){
        size_t n = q.size();

        for(size_t idx = 0;idx < n;idx++){
          TreeNode* nd = q.front();q.pop();
          int num = nd->val;
          arr.push_back(num);
          if(nd->left)q.push(nd->left);
          if(nd->right)q.push(nd->riht);
        }
      }
    } 
    int kthSmallest(TreeNode* root, int k) {
        sort(arr.begin(),arr.end());
        return arr[k+1];
    }
};

int main(){
  return 0;
}
