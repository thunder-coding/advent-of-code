#include "common.h"

#include <memory>
#include <stdexcept>
#include <string_view>

namespace Year2015::Day12 {
inline auto parseJSON(std::string_view::iterator& it,
                      const std::string_view::iterator& end)
    -> std::unique_ptr<JSON>;

inline auto parseJSONNumber(std::string_view::iterator& it,
                            const std::string_view::iterator& end)
    -> JSONNumber {
  bool neg = false;
  JSONNumber num = 0;
  if (*it == '-') {
    neg = true;
    it++;
  }
  if (it == end) {
    throw std::runtime_error(
        "Unexpected end of file after negative sign when parsing number.");
  }
  if (!(*it >= '0' && *it <= '9')) {
    throw std::runtime_error("Found invalid character when parsing number.");
  }
  while (it != end) {
    if (*it >= '0' && *it <= '9') {
      num *= 10;
      num += (*it - '0');
      it++;
      continue;
    }
    break;
  }
  if (neg) {
    num *= -1;
  }
  return num;
}
inline auto parseJSONString(std::string_view::iterator& it,
                            const std::string_view::iterator& end)
    -> JSONString {
  // Skip the '"'
  it++;

  JSONString str;
  while (true) {
    if (it == end) {
      throw std::runtime_error("Unexpected end of file when parsing string.");
    }
    if (*it == '"') {
      it++;
      return str;
    }
    str += *it;
    it++;
  }
}
inline auto parseJSONArray(std::string_view::iterator& it,
                           const std::string_view::iterator& end) -> JSONArray {
  JSONArray array;

  // Skip the '['
  it++;

  // Fast path for empty array
  if (it == end) {
    throw std::runtime_error("Unexpected end of file when parsing array.");
  }
  if (*it == ']') {
    it++;
    return array;
  }

  while (true) {
    array.push_back(parseJSON(it, end));
    if (it == end) {
      throw std::runtime_error("Unexpected end of file when parsing array.");
    }
    if (*it == ']') {
      it++;
      return array;
    }
    if (*it != ',') {
      throw std::runtime_error("Expected ',' when parsing array.");
    }
    it++;
  }
}
inline auto parseJSONObject(std::string_view::iterator& it,
                            const std::string_view::iterator& end)
    -> JSONObject {
  JSONObject object;

  // Skip the '{'
  it++;

  // Fast path for empty object
  if (it == end) {
    throw std::runtime_error("Unexpected end of file when parsing object.");
  }
  if (*it == '}') {
    it++;
    return object;
  }
  while (true) {
    // Key
    JSONString key = parseJSONString(it, end);
    if (it == end) {
      throw std::runtime_error("Unexpected end of file when parsing object.");
    }

    // ':'
    if (*it != ':') {
      throw std::runtime_error("Expected ':' when parsing object.");
    }
    it++;

    // Value
    object.emplace(key, parseJSON(it, end));

    if (it == end) {
      throw std::runtime_error("Unexpected end of file when parsing object.");
    }
    if (*it == '}') {
      it++;
      return object;
    }
    if (*it != ',') {
      throw std::runtime_error("Expected ',' when parsing object.");
    }
    it++;
  }
}

inline auto parseJSON(std::string_view::iterator& it,
                      const std::string_view::iterator& end)
    -> std::unique_ptr<JSON> {
  if (it == end) {
    throw std::runtime_error("Unexpected end of file when parsing JSON.");
  }

  switch (*it) {
    case '{':
      return std::make_unique<JSON>(parseJSONObject(it, end));
      break;
    case '[':
      return std::make_unique<JSON>(parseJSONArray(it, end));
      break;
    case '-':
    case '0' ... '9':
      return std::make_unique<JSON>(parseJSONNumber(it, end));
      break;
    case '"':
      return std::make_unique<JSON>(parseJSONString(it, end));
      break;
    case '\n':
    case '\r':
      throw std::runtime_error(
          "Whitespaces should never reach the JSON parser.");
    default:
      throw std::runtime_error("Unexpected character when parsing JSON.");
  }
}

auto JSON::parse(const std::string_view& input) -> std::unique_ptr<JSON> {
  auto it = input.begin();
  return parseJSON(it, input.end());
}
}  // namespace Year2015::Day12