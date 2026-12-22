#ifndef ADVENT_OF_CODE_YEAR2015_DAY11_PARSE_H
#define ADVENT_OF_CODE_YEAR2015_DAY11_PARSE_H

#include <string>
namespace Year2015::Day11 {
auto isValidPassword(const std::string& password) -> bool;
auto get_password(const std::string& input) -> std::string;
void next_password(std::string& password);
}  // namespace Year2015::Day11

#endif