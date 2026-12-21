#include <string>

#include "../solutions.h"

namespace Year2015::Day10 {

inline std::string produce(const char curr, const int count) {
  return std::to_string(count) + curr;
}

inline auto iter(const std::string& input) -> std::string {
  std::string ans = "";
  char curr = '\0';
  int count = 0;
  for (const auto& c : input) {
    if (c == '\n' || c == '\r') break;
    if (curr == c) {
      count++;
      continue;
    }
    if (count != 0) {
      ans += produce(curr, count);
    }
    curr = c;
    count = 1;
  }
  if (count != 0) {
    ans += produce(curr, count);
  }
  return ans;
}

auto Part2(const std::string& input) -> std::string {
  std::string ans = input;
  for (int i = 0; i < 50; i++) {
    ans = iter(ans);
  }
  return std::to_string(ans.size());
}
}  // namespace Year2015::Day10