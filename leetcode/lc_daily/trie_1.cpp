#include <atomic>
#include <bits/stdc++.h>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

struct PairHash {
  template <class T1, class T2> size_t operator()(const pair<T1, T2> &p) const {
    auto h1 = hash<T1>{}(p.first);
    auto h2 = hash<T2>{}(p.second);
    return h1 ^ (h2 << 1); // Bitwise combination of hashes
  }
};
struct Node {
  char ch;
  unordered_set<pair<int, int>, PairHash> adj_mp;
  Node(char sv) : ch(sv) {}
};
class Trie {
  vector<Node *> arr;
  set<string> prev;

public:
  Trie() {}

  void insert(string word) {
    char st = word[0];
    prev.insert(word);
    for (auto x : arr) {
      if (x->ch == st) {
        int sz = word.size();
        for (int i = 0; i < sz - 1; i++) {
          x->adj_mp.insert({word[i], word[i + 1]});
        }
        return;
      }
    }
    Node *tmp_head = nullptr;
    tmp_head->ch = word[0];
    int sz = word.size();
    for (int i = 0; i < sz - 1; i++) {
      tmp_head->adj_mp.insert({word[i], word[i + 1]});
    }
    return;
  }

  bool search(string word) {
    if (prev.count(word)) {
      return 1;
    }
    return 0;
  }

  bool startsWith(string prefix) {
    char st = prefix[0];
    for (auto x : arr) {
      if (x->ch == st) {
        // search inside of the adj f that word
        int sz = prefix.size();
        for (int i = 0; i < sz - 1; i++) {
          if (x->adj_mp.count({prefix[i], prefix[i + 1]})) {
            continue;
          } else {
            return false;
          }
        }
        return true;
      }
    }
    return false;
  }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */

int main() { return 0; }
