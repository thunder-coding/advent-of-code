#ifndef ADVENT_OF_CODE_YEAR2015_DAY19_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY19_COMMON_H

#include <string>
#include <string_view>
#include <vector>
namespace Year2015::Day19 {
struct Mapping {
  std::string from;
  std::string to;
};
struct Parsed {
  std::vector<Mapping> mapping;
  std::string molecule;
};
auto parse(const std::string_view& input) -> Parsed;
}  // namespace Year2015::Day19

#endif