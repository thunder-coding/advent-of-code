#include "common.h"

#include <array>
#include <cstdint>
#include <string_view>

#include "../../helpers/parser.h"

namespace Year2015::Day20 {
auto parse(const std::string_view& input) -> uint64_t {
  uint64_t res = 0;
  auto parser = Helpers::Parser(input);
  res = parser.eatNumber();
  parser.expectEmpty();
  return res;
}

constexpr uint64_t MAXN = 3'600'000;
constexpr std::array<uint64_t, MAXN + 1> makeSpf() {
  std::array<uint64_t, MAXN + 1> spf{};
  for (uint64_t i = 0; i <= MAXN; i++) {
    spf[i] = i;
  }
  for (uint64_t i = 2; i * i <= MAXN; ++i) {
    if (spf[i] == i) {  // i is prime
      for (uint64_t j = i * i; j <= MAXN; j += i) {
        if (spf[j] == j) {
          spf[j] = i;
        }
      }
    }
  }
  return spf;
}
constexpr std::array<uint64_t, MAXN + 1> spf = makeSpf();

auto sumOfFactors(uint64_t N) -> uint64_t {
  uint64_t tot = 1;
  while (N > 1) {
    uint64_t p = spf[N];
    uint64_t s = 1, ps = 1;
    while (N % p == 0) {
      N /= p;
      ps *= p;
      s += ps;
    }
    tot *= s;
  }
  return tot;
}
}  // namespace Year2015::Day20