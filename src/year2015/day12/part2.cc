#include <cstdint>
#include <string>
#include <type_traits>
#include <variant>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day12 {

auto Part2(const std::string& input) -> std::string {
  auto json = JSON::parse(input);

  auto walk = [](this const auto& self, const JSON& node) -> long {
    return std::visit(
        [&self](const auto& arg) -> long {
          using T = std::decay_t<decltype(arg)>;

          if constexpr (std::is_same_v<T, JSONNumber>) {
            return arg;
          } else if constexpr (std::is_same_v<T, JSONString>) {
            return 0;
          } else if constexpr (std::is_same_v<T, JSONObject>) {
            long res = 0;
            for (const auto& [_, value] : arg) {
              if (std::holds_alternative<JSONString>(*value) &&
                  std::get<JSONString>(*value) == "red") {
                return 0;
              }
              res += self(*value);
            }
            return res;
          } else if constexpr (std::is_same_v<T, JSONArray>) {
            long res = 0;
            for (const auto& element : arg) {
              res += self(*element);
            }
            return res;
          } else {
            static_assert(false, "Unhandled JSON variant alternative.");
          }
        },
        node);
  };

  int64_t ans = walk(*json);

  return std::to_string(ans);
}
}  // namespace Year2015::Day12