#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
  double myPow(double x, int n) {
    int tmp = abs(n);
    double ans = x;
    double pow_ten = 10;
    while (tmp--) {
      ans *= x;
      pow_ten *= 10;
    }
    if (n < 0)
      ans /= pow_ten;
    return ans;
  }
};

int main() {
  // lc requieres none
}
