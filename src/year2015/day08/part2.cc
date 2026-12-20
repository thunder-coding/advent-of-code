#include <cstddef>
#include <format>
#include <stdexcept>
#include <string>

#include "../solutions.h"

namespace Year2015::Day08 {

inline int encodeEscape(size_t& i, const std::string& input) {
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
    return 1;
  }
  // Consume the next character after '\\'
  i++;
  if (input[i - 1] == '\\' || input[i - 1] == '\"') {
    return 2;
  }
  return 1;
}

inline int encodeString(size_t& i, const std::string& input) {
  // Consume the '"'
  i++;
  // Start counter with 6 for the opening and closing quotes escaped with their
  // quote removing 2 as we only need to report the difference
  int ans = 6 - 2;
  while (i < input.size()) {
    if (input[i] == '\\') {
      ans += encodeEscape(i, input);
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

auto Part2(const std::string& input) -> std::string {
  int ans = 0;
  for (size_t i = 0; i < input.size();) {
    if (input[i] == '"') {
      ans += encodeString(i, input);
      continue;
    }
    // Ignore new line characters
    if (input[i] == '\n' || input[i] == '\r') {
      i++;
      continue;
    }
    throw std::runtime_error(std::format("Found non-string literals {}", i));
  }
  return std::to_string(ans);
}
}  // namespace Year2015::Day08