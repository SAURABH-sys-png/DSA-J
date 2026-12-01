#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int main() {
  vector<int> a = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
  sort(a.begin(), a.end());

  auto just_big = lower_bound(a.begin(), a.end(), 7);
  auto lw = upper_bound(a.begin(), a.end(), 7);

  cout << "upper bound : " << *lw << endl;
  cout << "Lower bound : " << *just_big << endl;

  return 0;
}
