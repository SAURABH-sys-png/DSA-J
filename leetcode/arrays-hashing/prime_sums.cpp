#include <bits/stdc++.h>
using namespace std;



vector<int> primes;
vector<int> primesUpTo(int n) {
    if (n < 2) return primes;

    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (long long i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (long long j = i * i; j <= n; j += i)
                isPrime[j] = false;
        }
    }

    for (int i = 2; i <= n; i++)
        if (isPrime[i])
            primes.push_back(i);
    sort(primes.begin(),primes.end());
    return primes;
}

class Solution {
public:
    vector<int> maxPrimes(int n, int s) {
        
    }
};

int main(){
  return 0;
}
