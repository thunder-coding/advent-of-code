#ifndef ADVENT_OF_CODE_YEAR2015_DAY12_PARSE_H
#define ADVENT_OF_CODE_YEAR2015_DAY12_PARSE_H

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
namespace Year2015::Day12 {

struct JSON;

using JSONNumber = int64_t;
using JSONString = std::string;
using JSONArray = std::vector<std::unique_ptr<JSON>>;
using JSONObject = std::map<JSONString, std::unique_ptr<JSON>>;
using _JSONVariant =
    std::variant<JSONNumber, JSONString, JSONArray, JSONObject>;

struct JSON : _JSONVariant {
  static auto parse(const std::string_view& input) -> std::unique_ptr<JSON>;
};

}  // namespace Year2015::Day12

#endif