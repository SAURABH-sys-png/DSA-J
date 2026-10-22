#include <bits/stdc++.h>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <chrono>
using namespace std;

int main() {
  try {
    std::system("g++ code.cpp -o tst");
    auto st = std::chrono::steady_clock::now();

    std::system("./tst < input.txt");

    auto end = std::chrono::steady_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end-st);
    std::cout << "Time taken is :" << duration.count() << '\n';
  }
  catch (const std::exception& e) {
    std::cout << "there was some error: " << e.what() << '\n';
  }
}
