#include <format>
#include <stdexcept>
#include <string>
#include <vector>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day16 {

auto Part2(const std::string& input) -> std::string {
  const auto sues = parse(input);
  const Sue targetSue = {
      .children = 3,
      .cats = 7,
      .samoyeds = 2,
      .pomeranians = 3,
      .akitas = 0,
      .vizslas = 0,
      .goldfish = 5,
      .trees = 3,
      .cars = 2,
      .perfumes = 1,
  };
  std::vector<int> res = {};
  for (int i = 1; i <= sues.size(); i++) {
    const auto& sue = sues[i - 1];
    if (sue.children != -1 && sue.children != targetSue.children) continue;
    if (sue.cats != -1 && sue.cats <= targetSue.cats) continue;
    if (sue.samoyeds != -1 && sue.samoyeds != targetSue.samoyeds) continue;
    if (sue.pomeranians != -1 && sue.pomeranians >= targetSue.pomeranians)
      continue;
    if (sue.akitas != -1 && sue.akitas != targetSue.akitas) continue;
    if (sue.vizslas != -1 && sue.vizslas != targetSue.vizslas) continue;
    if (sue.goldfish != -1 && sue.goldfish >= targetSue.goldfish) continue;
    if (sue.trees != -1 && sue.trees <= targetSue.trees) continue;
    if (sue.cars != -1 && sue.cars != targetSue.cars) continue;
    if (sue.perfumes != -1 && sue.perfumes != targetSue.perfumes) continue;
    res.push_back(i);
  }

  if (res.size() != 1) {
    throw std::runtime_error(std::format(
        "Expected only one sue to be found, found {}.", res.size()));
  }
  return std::to_string(res[0]);
}
}  // namespace Year2015::Day16