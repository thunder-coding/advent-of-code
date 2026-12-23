#ifndef ADVENT_OF_CODE_YEAR2015_DAY16_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY16_COMMON_H

#include <string_view>
#include <vector>
namespace Year2015::Day16 {
struct Sue {
  int children = -1;
  int cats = -1;
  int samoyeds = -1;
  int pomeranians = -1;
  int akitas = -1;
  int vizslas = -1;
  int goldfish = -1;
  int trees = -1;
  int cars = -1;
  int perfumes = -1;
};

auto parse(const std::string_view& input) -> std::vector<Sue>;
}  // namespace Year2015::Day16

#endif