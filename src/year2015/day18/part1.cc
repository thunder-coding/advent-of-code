#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day18 {

auto Part1(const std::string& input) -> std::string {
  auto lights = parse(input);
  for (int i = 0; i < ITER; i++) {
    simulate(lights);
  }
  return std::to_string(count_on(lights));
}
}  // namespace Year2015::Day18