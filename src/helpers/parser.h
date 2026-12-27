#ifndef ADVENT_OF_CODE_SRC_HELPERS_PARSER_H
#define ADVENT_OF_CODE_SRC_HELPERS_PARSER_H
#include <array>
#include <cstdint>
#include <optional>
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
  [[nodiscard]] std::array<Parser, 2> splitOnce(
      const std::string_view& other) const;
  [[nodiscard]] std::optional<std::array<Parser, 2>> maybeSplitOnce(
      const std::string_view& other) const noexcept;
  [[nodiscard]] std::string eatTill(char ch);
  [[nodiscard]] uint64_t eatNumber() noexcept;
  [[nodiscard]] int64_t eatSignedNumber() noexcept;
  void eatPrefix(const std::string_view& prefix);
  [[nodiscard]] bool maybeEatPrefix(const std::string_view& prefix) noexcept;
  void eatSuffix(const std::string_view& suffix);
  [[nodiscard]] bool maybeEatSuffix(const std::string_view& prefix) noexcept;
  void expectEmpty();
  [[nodiscard]] bool isEmpty() const noexcept;
};
}  // namespace Helpers
#endif