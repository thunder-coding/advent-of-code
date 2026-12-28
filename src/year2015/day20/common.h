#ifndef ADVENT_OF_CODE_YEAR2015_DAY20_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY20_COMMON_H

#include <cstdint>
#include <string_view>
namespace Year2015::Day20 {
auto parse(const std::string_view& input) -> uint64_t;
auto sumOfFactors(uint64_t N) -> uint64_t;
}  // namespace Year2015::Day20

#endif