#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
#include <ctime>
#include <ostream>
using namespace std;
#define ll long long

int main() {
  int n;

  cin >> n;

  ll mini_indi_num = LLONG_MAX;
  ll maxi_indi_num = LLONG_MIN;

  ll sum_mini = 0;
  ll sum_maxi = 0;
  ll sum = 0;
  while (n--) {
    ll tmp;
    cin >> tmp;
    sum += tmp;
    mini_indi_num = min(tmp, mini_indi_num);
    maxi_indi_num = max(tmp, maxi_indi_num);
    sum_maxi = max(sum_maxi, sum);
    sum_mini = min(sum_mini, sum);
  }

  ll ans = cout < < < < endl;
  return 0;
}
