#include <algorithm>
#include <cstdint>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#include "../../helpers/parser.h"
#include "../solutions.h"

namespace Year2015::Day17 {

auto Part1(const std::string& input) -> std::string {
  auto containers = Helpers::Parser(input).lines() |
                    std::views::transform([](Helpers::Parser line) {
                      const auto num = line.eatNumber();
                      line.expectEmpty();
                      return num;
                    }) |
                    std::ranges::to<std::vector>();
  std::ranges::sort(containers);
  int ans = 0;
  auto dfs = [&ans](this const auto& dfs, const std::span<uint64_t>& containers,
                    int remaining_eggnog) {
    if (containers.size() == 0) {
      if (remaining_eggnog == 0) {
        ans += 1;
      }
      return;
    }

    if (containers[0] <= remaining_eggnog) {
      dfs(containers.subspan(1), remaining_eggnog - containers[0]);
    }
    dfs(containers.subspan(1), remaining_eggnog);
  };
  dfs(containers, 150);
  return std::to_string(ans);
}
}  // namespace Year2015::Day17