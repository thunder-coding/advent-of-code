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
  Parser(const std::string_view::iterator& beg,
         const std::string_view::iterator& end);
  [[nodiscard]] std::string_view get() const;
  [[nodiscard]] std::vector<Parser> lines() const;
  [[nodiscard]] std::vector<Parser> split(const std::string_view& other) const;
  [[nodiscard]] std::string eatTill(char ch);
  [[nodiscard]] uint64_t eatNumber();
  [[nodiscard]] int64_t eatSignedNumber();
  void eatPrefix(const std::string_view& prefix);
  void eatSuffix(const std::string_view& suffix);
  void expectEmpty();
};
}  // namespace Helpers
#endif