#include <cstdint>
#include <string>
#include <utility>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day20 {

auto Part1(const std::string& input) -> std::string {
  uint64_t N = parse(input) / 10;

  for (uint64_t ans = 1; ans <= N; ans++) {
    if (sumOfFactors(ans) >= N) {
      return std::to_string(ans);
    }
  }
  std::unreachable();
}
}  // namespace Year2015::Day20