#include <cstdint>
#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day20 {

inline auto deliveredPresents(const uint64_t N) -> uint64_t {
  uint64_t tot = 0;
  for (uint64_t k = 1; k <= 50; k++) {
    if (N % k == 0) {
      tot += N / k;
    }
  }
  return 11 * tot;
}

auto Part2(const std::string& input) -> std::string {
  uint64_t N = parse(input);
  // H_N = 1/1 + 1/2 + ... + 1/N
  // H_50 = 4.499205338329423
  // H_50 * 11 = 49.49125872162365
  // So safe lower bound is N / 50
  for (uint64_t i = N / 50;; i++) {
    if (deliveredPresents(i) >= N) {
      return std::to_string(i);
    }
  }
}
}  // namespace Year2015::Day20