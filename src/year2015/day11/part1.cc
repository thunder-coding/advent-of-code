#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day11 {

auto Part1(const std::string& input) -> std::string {
  std::string password = get_password(input);
  while (true) {
    if (isValidPassword(password)) {
      return password;
    }
    next_password(password);
  }
}
}  // namespace Year2015::Day11