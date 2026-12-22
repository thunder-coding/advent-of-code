#ifndef ADVENT_OF_CODE_YEAR2015_DAY13_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY13_COMMON_H

#include <map>
#include <string>
#include <string_view>
#include <vector>
namespace Year2015::Day13 {

struct Order {
  Order() = delete;
  Order(Order&) = delete;
  Order(int n);
  std::vector<int> vec;
  auto next() -> bool;
};

struct DinnerTable {
  std::map<std::string, int> guests;
  std::map<std::pair<int, int>, int> happiness;
  auto totalHappiness(const Order&) -> int;
};
auto parse(const std::string_view& input) -> DinnerTable;

}  // namespace Year2015::Day13

#endif