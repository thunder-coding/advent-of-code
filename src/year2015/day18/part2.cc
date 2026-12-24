#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day18 {

auto Part2(const std::string& input) -> std::string {
  auto lights = parse(input);
  const auto turnOnCorners = [&lights]() {
    for (const auto& x : {0, N - 1}) {
      for (const auto& y : {0, N - 1}) {
        lights[x][y] = {true, true};
      }
    }
  };
  for (int i = 0; i < ITER; i++) {
    turnOnCorners();
    ;
    simulate(lights);
  }
  turnOnCorners();
  ;
  return std::to_string(count_on(lights));
}
}  // namespace Year2015::Day18