#include <algorithm>
#include <cstdint>
#include <limits>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#include "../../helpers/parser.h"
#include "../solutions.h"

namespace Year2015::Day17 {

auto Part2(const std::string& input) -> std::string {
  auto containers = Helpers::Parser(input).lines() |
                    std::views::transform([](Helpers::Parser line) {
                      const auto num = line.eatNumber();
                      line.expectEmpty();
                      return num;
                    }) |
                    std::ranges::to<std::vector>();
  std::ranges::sort(containers);
  int ans = 0;
  int len = std::numeric_limits<int>::max();
  auto dfs = [&ans, &len](this const auto& dfs,
                          const std::span<uint64_t>& containers,
                          int remaining_eggnog, int current_len) {
    if (containers.size() == 0) {
      if (remaining_eggnog == 0) {
        if (current_len < len) {
          len = current_len;
          ans = 0;
        }
        if (current_len == len) {
          ans += 1;
        }
      }
      return;
    }

    if (containers[0] <= remaining_eggnog) {
      dfs(containers.subspan(1), remaining_eggnog - containers[0],
          current_len + 1);
    }
    dfs(containers.subspan(1), remaining_eggnog, current_len);
  };
  dfs(containers, 150, 0);
  return std::to_string(ans);
}
}  // namespace Year2015::Day17