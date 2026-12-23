#ifndef ADVENT_OF_CODE_SRC_HELPERS_PARSER_H
#define ADVENT_OF_CODE_SRC_HELPERS_PARSER_H
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace Helpers {
struct Parser {
  std::string_view::iterator it;
  std::string_view::iterator end;
  Parser(const std::string_view& input);
  [[nodiscard]] static std::vector<Parser> lines(const std::string_view& input);
  [[nodiscard]] std::string eatTill(char ch);
  [[nodiscard]] uint64_t eatNumber();
  [[nodiscard]] int64_t eatSignedNumber();
  void eatPrefix(const std::string_view& prefix);
  void eatSuffix(const std::string_view& suffix);
  void expectEmpty();
};
[[nodiscard]] inline std::vector<Parser> Parser::lines(
    const std::string_view& input) {
  auto it = input.begin();
  auto end = input.end();
  std::vector<Parser> result;
  auto line_start = it;

  while (line_start != end) {
    auto line_end = line_start;
    while (line_end != end && *line_end != '\n') {
      ++line_end;
    }

    auto next_start = line_end;
    if (next_start != end) {
      next_start++;
    }
    if (line_end != line_start && *(line_end - 1) == '\r') {
      --line_end;
    }

    result.push_back(std::string_view(line_start, line_end));

    line_start = next_start;
  }

  return result;
}
}  // namespace Helpers
#endif