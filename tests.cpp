#include <bits/stdc++.h>
#include "search.hpp"

int main() {
  Func f = [](const float x) -> float {
    return -0.5f * x * x + SQRT_2 * x + SQRT_3;
  };

  using namespace std::chrono;
  using Clock = high_resolution_clock;
  struct Interval { float a; float b; };

  std::ofstream fout;

  std::vector<Interval> ab_v;
  {
    float a = 1.0f;
    float b = 2.0f;
    while(b - a < 1100) {
      ab_v.push_back({ a, b });
      // const float add = (PHI - 1) * (b - a) * 0.5f;
      const float add = 11.0f;
      a -= add;
      b += add;
    }
  }

  float eps_v[] = {1e-1f, 1e-2f, 1e-3f, 1e-4f};

  fout.open("test_data_tern.csv");
  fout << "a,b,eps,time_us,iterations,func_evaluations,x,f_x\n";

  for(const float eps : eps_v) {
    for(const auto[a, b] : ab_v) {
      std::cout << "L = " << b-a << ", eps = " << eps << std::endl;
      auto c = Clock::now();
      Answer ans = ternary(a, b, f, eps);
      auto time_us = duration_cast<microseconds>(Clock::now() - c).count();
      fout << a << ',' << b << ',' << eps << ',' << time_us << ',';
      fout << ans.iterations << ',' << ans.func_evaluations << ',';
      fout << ans.x << ',' << ans.f_x << '\n';
    }
  }

  fout.flush();
  fout.close();

  fout.open("test_data_golden.csv");
  fout << "a,b,eps,time_us,iterations,func_evaluations,x,f_x\n";

  for(const float eps : eps_v) {
    for(const auto[a, b] : ab_v) {
      std::cout << "L = " << b-a << ", eps = " << eps << std::endl;
      auto c = Clock::now();
      Answer ans = golden_section(a, b, f, eps);
      auto time_us = duration_cast<microseconds>(Clock::now() - c).count();
      fout << a << ',' << b << ',' << eps << ',' << time_us << ',';
      fout << ans.iterations << ',' << ans.func_evaluations << ',';
      fout << ans.x << ',' << ans.f_x << '\n';
    }
  }

  fout.flush();
  fout.close();
      
  return 0;
}
