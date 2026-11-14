#include <bits/stdc++.h>
using namespace std;

#define ll long long
ll smallest_pf(ll n) {
    if (n % 2 == 0)
        return 2;
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0)
            return i;
    }
    return n;
}
class Solution {
public:
    long long minimumMaxValue(int n, int index, int value) {
        n = (ll)n;
        index = (ll)index;
        value = (ll)value;
        if (value == 1)
            return -1;
        ll tmp = smallest_pf(value);
        if (tmp == value && index != 0)
            return -1;

        long long just_prev = (long long)(value - tmp);
        ll cnt = just_prev / 2;
        if (cnt < index)
            return -1;
        ll just_nxt = value + tmp;
        // index = 0; and n = 4
        long long nth_term = (long long)(just_nxt + (n - index - 1 - 1) * 2);
        return nth_term;
    }
};


int main(){
  return 0;
}
