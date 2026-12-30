#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Node {
  int dt;
  Node *lft;
  Node *rht;
  Node *p;
  Node(int data) : dt(data), lft(nullptr), rht(nullptr) {}
};
Node *head = nullptr;
Node *insert(Node *head, int val) {
  Node *nd = new Node(val);
  if (!head) {
    return nd;
  }
  Node *itr = head;
  while (!itr)
    itr = itr->lft;
  itr->lft = nd;

  // pick the right position
}

int main() {
  cin.tie(nullptr);
  ios_base::sync_with_stdio(false);
}
