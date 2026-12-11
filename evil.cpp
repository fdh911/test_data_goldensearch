#include <bits/stdc++.h>
#include <chrono>
#include <fstream>
#include "search.hpp"

int main() {
  using namespace std::chrono;
  using Clock = high_resolution_clock;

  std::vector<float> test_values;
  for(float x = -100.0f; x <= 100.0f; x += 1.0f)
    test_values.push_back(x);

  std::ofstream fout;
  fout.open("evil_func.csv");

  fout << "x,f_x,time_ms\n";

  std::cout << "evaluating evil..\n" << std::endl;

  for(const float x : test_values) {
    auto c = Clock::now();
    const float f_x = evil_func(x);
    auto time = duration_cast<milliseconds>(Clock::now() - c).count();
    fout << x << ',' << f_x << ',' << time << '\n';
    std::cout << time << '\n';
  }

  fout.flush();
  fout.close();

  return 0;
}
