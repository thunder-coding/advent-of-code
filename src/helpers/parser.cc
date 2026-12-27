#include "parser.h"

#include <cstdint>
#include <format>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
namespace Helpers {
Parser::Parser(const std::string_view& input)
    : it(input.begin()), end(input.end()) {
  // Get rid of trailing new line
  if (end != it && *(end - 1) == '\n') {
    --end;
    if (end != it && *(end - 1) == '\r') {
      --end;
    }
  }
}
Parser::Parser(const std::string_view::iterator& beg,
               const std::string_view::iterator& end)
    : Parser(std::string_view(beg, end)) {}

[[nodiscard]] std::vector<Parser> Parser::lines() const {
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

[[nodiscard]] std::string_view Parser::get() const {
  return std::string_view(it, end);
}

[[nodiscard]] std::vector<Parser> Parser::split(
    const std::string_view& other) const {
  std::vector<Parser> result;
  auto start = it;

  while (start != end) {
    std::string_view remaining(start, end);
    auto find = remaining.find(other);
    if (find == std::string_view::npos) {
      result.emplace_back(start, end);
      break;
    }
    result.emplace_back(start, start + find);
    start += (find + other.length());
  }
  return result;
}
[[nodiscard]] std::array<Parser, 2> Parser::splitOnce(
    const std::string_view& other) const {
  std::string_view sv(it, end);
  auto find = sv.find(other);
  if (find == std::string_view::npos) {
    throw std::runtime_error(std::format("Expected splitting with {}.", other));
  }
  return {Parser(it, it + find), Parser(it + find + other.size(), end)};
}
[[nodiscard]] std::optional<std::array<Parser, 2>> Parser::maybeSplitOnce(
    const std::string_view& other) const noexcept {
  std::string_view sv(it, end);
  auto find = sv.find(other);
  if (find == std::string_view::npos) {
    return std::nullopt;
  }
  return std::optional<std::array<Parser, 2>>(
      {Parser(it, it + find), Parser(it + find + other.size(), end)});
}

[[nodiscard]] std::string Parser::eatTill(const char ch) {
  std::string s = "";
  while (it != end && *it != ch) {
    s += *it;
    it++;
  }
  return s;
}

[[nodiscard]] uint64_t Parser::eatNumber() noexcept {
  uint64_t num = 0;
  while (it != end && *it >= '0' && *it <= '9') {
    num *= 10;
    num += (*it - '0');
    it++;
  }
  return num;
}
[[nodiscard]] int64_t Parser::eatSignedNumber() noexcept {
  if (it != end && *it == '-') {
    it++;
    return -this->eatNumber();
  }
  return this->eatNumber();
}
void Parser::eatPrefix(const std::string_view& prefix) {
  std::string_view str(it, end);
  if (!str.starts_with(prefix)) {
    throw std::runtime_error(
        std::format("Expected prefix \"{}\" not found.", prefix));
  }
  it += prefix.length();
}
[[nodiscard]] bool Parser::maybeEatPrefix(
    const std::string_view& prefix) noexcept {
  std::string_view str(it, end);
  if (!str.starts_with(prefix)) {
    return false;
  }
  it += prefix.length();
  return true;
}
void Parser::eatSuffix(const std::string_view& suffix) {
  std::string_view str(it, end);
  if (!str.ends_with(suffix)) {
    throw std::runtime_error(
        std::format("Expected suffix \"{}\" not found.", suffix));
  }
  end -= suffix.length();
}
[[nodiscard]] bool Parser::maybeEatSuffix(
    const std::string_view& suffix) noexcept {
  std::string_view str(it, end);
  if (!str.ends_with(suffix)) {
    return false;
  }
  end -= suffix.length();
  return true;
}
void Parser::expectEmpty() {
  if (it != end) {
    throw std::runtime_error(
        std::format("Expected string to be empty, found \"{}\"",
                    std::string_view(it, end)));
  }
}
bool Parser::isEmpty() const noexcept { return it == end; }
}  // namespace Helpers