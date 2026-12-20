#include <cstddef>
#include <format>
#include <stdexcept>
#include <string>

#include "../solutions.h"

namespace Year2015::Day08 {

inline int consumeEscape(size_t& i, const std::string& input) {
  // Consume the '\\'
  i++;
  if (i >= input.size()) {
    throw std::runtime_error("Expected escape sequence.");
  }
  // Hexadecimal
  if (input[i] == 'x') {
    // Consume the 'x'
    i++;
    if (i >= input.size() || !((input[i] >= '0' && input[i] <= '9') ||
                               (input[i] >= 'a' && input[i] <= 'f'))) {
      throw std::runtime_error("Hexadecimal escape sequence not terminated.");
    }
    // Consume the first digit of the hex
    i++;
    if (i >= input.size() || !((input[i] >= '0' && input[i] <= '9') ||
                               (input[i] >= 'a' && input[i] <= 'f'))) {
      throw std::runtime_error("Hexadecimal escape sequence not terminated.");
    }
    // Consume the second digit of the hex
    i++;
    return 3;
  }
  // Consume the next character after '\\'
  i++;
  return 1;
}

inline int consumeString(size_t& i, const std::string& input) {
  // Consume the '"'
  i++;
  // Start counter with 2 for the opening and closing quotes
  int ans = 2;
  while (i < input.size()) {
    if (input[i] == '\\') {
      ans += consumeEscape(i, input);
      continue;
    }
    if (input[i] == '"') {
      // Consume the closing '"'
      i++;
      return ans;
    }
    // Consume any other characters in the string
    i++;
  }
  throw std::runtime_error("Non-terminated string literal found.");
}

auto Part1(const std::string& input) -> std::string {
  int ans = 0;
  for (size_t i = 0; i < input.size();) {
    if (input[i] == '"') {
      ans += consumeString(i, input);
      continue;
    }
    // Ignore new line characters
    if (input[i] == '\n' || input[i] == '\r') {
      i++;
      continue;
    }
    throw std::runtime_error("Found non-string literals.");
  }
  return std::to_string(ans);
}
}  // namespace Year2015::Day08