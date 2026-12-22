#include "common.h"

#include <cstddef>
#include <set>
#include <stdexcept>

namespace Year2015::Day11 {
auto isValidPassword(const std::string& password) -> bool {
  // One increasing straight of three
  bool flag = false;
  for (size_t i = 0; i + 2 < password.size(); i++) {
    if (password[i] + 1 == password[i + 1] &&
        password[i + 1] + 1 == password[i + 2]) {
      flag = true;
      break;
    }
  }
  if (!flag) {
    return false;
  }

  // No i, o, or l
  for (size_t i = 0; i < password.size(); i++) {
    switch (password[i]) {
      case 'i':
      case 'o':
      case 'l':
        return false;
        break;
      default:
        break;
    }
  }

  // Atleast two different non-overlapping pair of letters
  std::set<char> m;
  for (size_t i = 0; i + 1 < password.size(); i++) {
    if (password[i] == password[i + 1]) {
      m.emplace(password[i]);
    }
  }
  if (m.size() < 2) {
    return false;
  }

  return true;
}

auto get_password(const std::string& input) -> std::string {
  std::string password = "";
  for (size_t i = 0; i < input.size(); i++) {
    if (input[i] == '\n' || input[i] == '\r') {
      break;
    }
    if (!(input[i] >= 'a' && input[i] <= 'z')) {
      throw std::runtime_error(
          "The password should only consist of lowercase characters.");
    }
    password += input[i];
  }
  return password;
}

void next_password(std::string& password) {
  if (password.size() == 0) {
    return;
  }

  for (auto it = password.rbegin(); it != password.rend(); it++) {
    if (*it == 'z') {
      *it = 'a';
    } else {
      (*it)++;
      break;
    }
  }
}
}  // namespace Year2015::Day11