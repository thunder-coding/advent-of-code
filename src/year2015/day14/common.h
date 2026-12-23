#ifndef ADVENT_OF_CODE_YEAR2015_DAY14_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY14_COMMON_H

#include <string>
#include <vector>
namespace Year2015::Day14 {
struct Reindeer {
  std::string name;
  int flySpeed;
  int flyTime;
  int restTime;
  int calculatePos(const int time) const;
};
auto parse(const std::string_view& input) -> std::vector<Reindeer>;
}  // namespace Year2015::Day14

#endif