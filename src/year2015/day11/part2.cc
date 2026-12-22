#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day11 {

auto Part2(const std::string& input) -> std::string {
  std::string password = get_password(input);
  int i = 0;
  while (true) {
    if (isValidPassword(password)) i++;
    if (i == 2) [[unlikely]] {
      return password;
    }
    next_password(password);
  }
}
}  // namespace Year2015::Day11