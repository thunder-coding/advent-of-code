#ifndef ADVENT_OF_CODE_YEAR2015_DAY18_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY18_COMMON_H

#include <format>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

constexpr auto N = 100;
constexpr auto ITER = 100;

namespace Year2015::Day18 {

auto parse(const std::string_view& input)
    -> std::vector<std::vector<std::pair<bool, bool>>>;

void simulate(std::vector<std::vector<std::pair<bool, bool>>>& lights);
auto count_on(const std::vector<std::vector<std::pair<bool, bool>>>& lights)
    -> int;
}  // namespace Year2015::Day18

#endif