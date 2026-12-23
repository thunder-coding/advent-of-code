#include <algorithm>
#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day14 {
auto Part1(const std::string& input) -> std::string {
  constexpr auto duration = 2503;
  auto reindeers = parse(input);
  int max = 0;
  for (const auto& reindeer : reindeers) {
    max = std::max(max, reindeer.calculatePos(duration));
  }
  return std::to_string(max);
}
}  // namespace Year2015::Day14