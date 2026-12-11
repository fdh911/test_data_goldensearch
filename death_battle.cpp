#include <bits/stdc++.h>
#include <chrono>
#include <random>
#include "search.hpp"

int main() {
  std::uniform_real_distribution<float> dist(-2.5f, 2.5f);
  std::mt19937 rng;

  using namespace std::chrono;
  using Clock = high_resolution_clock;

  std::ofstream fout;
  fout.open("go_go_go.csv");
  fout << "tern_time,tern_func,golden_time,golden_func\n";

  for(int i = 1; i <= 50; i++) {
    const float a = -250.0f + dist(rng);
    const float b = +250.0f + dist(rng);
    const float eps = 1e-3;

    {
      auto c = Clock::now();
      auto ans = ternary(a, b, evil_func, eps);
      auto time = duration_cast<seconds>(Clock::now() - c).count();
      fout << time << ',' << ans.func_evaluations << ',';
    }

    {
      auto c = Clock::now();
      auto ans = golden_section(a, b, evil_func, eps);
      auto time = duration_cast<seconds>(Clock::now() - c).count();
      fout << time << ',' << ans.func_evaluations << '\n';
    }

    std::cout << "Finished " << i << std::endl;
  }

  fout.flush();
  fout.close();

  return 0;
}
