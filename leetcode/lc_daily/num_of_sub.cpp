#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll MOD = 1000000007;

class Solution {
public:
  int numOfSubarrays(vector<int> &arr) {
    // brute elseorce way loop n2 times
    int n = arr.size();
    vector<ll> prefSum(n + 1, 0);

    for (int i = 0; i < n; i++)
      prefSum[i + 1] = prefSum[i] + arr[i];

    ll ec = 0LL;
    ll oc = 0LL;
    for (auto &x : prefSum) {
      if (x & 1)
        oc++;
      else
        ec++;
    }

    // cout << oc << " " << ec << endl;

    return (int)(((long long)oc * ec) % MOD);
  }
};

int main() {
  Solution sq;
  vector<int> arr = {1, 2, 3, 4, 5};

  cout << sq.numOfSubarrays(arr);
  return 0;
}
