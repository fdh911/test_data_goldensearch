#include <cmath>

constexpr float PHI = 1.618f;
constexpr float REC_PHI = PHI - 1;
constexpr float SQRT_2 = 1.4142135623f;
constexpr float SQRT_3 = 1.7320508075f;
using Func = float(*)(float);

struct Answer {
  float x = NAN;
  float f_x = NAN;
  int iterations = 0;
  int func_evaluations = 0;
};

Answer ternary(float a, float b, Func f, float eps) {
  Answer ans;
  float L = b - a;

  while(L > eps) {
    const float c = a + 0.33f * L;
    const float d = a + 0.66f * L;

    if(f(c) < f(d))
      a = c;
    else
      b = d;

    L = b - a;
    ans.func_evaluations += 2;
    ans.iterations++;
  }

  ans.x = 0.5f * (a + b);
  ans.f_x = f(ans.x);
  ans.func_evaluations++;
  return ans;
}

Answer golden_section(float a, float b, Func f, float eps) {
  Answer ans;
  float L = b - a;
  float c = b - REC_PHI * L;
  float d = a + REC_PHI * L;
  float f_c = f(c);
  float f_d = f(d);
  ans.func_evaluations = 2;

  while(L > eps) {
    L = d - a;

    if(f_c < f_d) {
      a = c;
      c = d;
      f_c = f_d;
      d = a + REC_PHI * L;
      f_d = f(d);
    }

    else {
      b = d;
      d = c;
      f_d = f_c;
      c = b - REC_PHI * L;
      f_c = f(c);
    }

    if (c >= d) {
      c = b - REC_PHI * (b - a);
      d = a + REC_PHI * (b - a);
      f_c = f(c);
      f_d = f(d);
      ans.func_evaluations += 2;
    }

    ans.func_evaluations++;
    ans.iterations++;
  }

  ans.x = 0.5f * (a + b);
  ans.f_x = f(ans.x);
  ans.func_evaluations++;
  return ans;
}

float evil_func(float x) {
  const float dx = 0.001f;

  float value = 0.0f;

  for(int n = 1; n <= 100; n++) {
    float term = std::sin(std::sqrt(n));

    float exponent = n * x / 67006.0f;
    term *= std::exp(-exponent * exponent);

    float integral = 0.0f;
    for(float i = 1; i <= n; i += dx)
      integral += std::sqrt(std::exp(i / 348.0f) / i);
    term *= integral;

    value += term;
  }

  value += 103.0f;
  return value;
}
