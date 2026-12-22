#include "common.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <stdexcept>
#include <string>
#include <string_view>

namespace Year2015::Day13 {

Order::Order(int n) {
  this->vec.resize(n);
  for (int i = 0; i < n; i++) {
    vec[i] = i;
  }
}
auto Order::next() -> bool {
  auto beg = this->vec.begin();
  beg++;
  auto end = this->vec.end();

  return std::next_permutation(beg, end);
}

auto DinnerTable::totalHappiness(const Order& order) -> int {
  int tot = 0;
  for (int i = 0; i + 1 < order.vec.size(); i++) {
    tot += this->happiness[{order.vec[i], order.vec[i + 1]}];
  }
  tot += this->happiness[{order.vec[order.vec.size() - 1], order.vec[0]}];
  return tot;
}

inline int parseGuest(std::string_view::iterator& it,
                      const std::string_view::iterator& end,
                      DinnerTable& table) {
  std::string guest = "";
  while (it != end && std::isalpha(*it)) {
    guest += *it;
    it++;
  }
  if (table.guests.find(guest) == table.guests.end()) {
    table.guests.emplace(guest, table.guests.size());
  }
  return table.guests[guest];
}

inline int parseHappiness(std::string_view::iterator& it,
                          const std::string_view::iterator& end,
                          DinnerTable& table) {
  std::string_view str(it, end);
  bool neg;
  if (str.starts_with("gain ")) {
    neg = false;
  } else if (str.starts_with("lose ")) {
    neg = true;
  } else {
    throw std::runtime_error(
        "Expected either lose or gain when parsing happiness.");
  }
  it += (std::string_view("gain").length() + 1);

  if (it == end) {
    throw std::runtime_error(
        "Unexpected end of file when trying to read happiness, found no "
        "number.");
  }
  if (!(*it >= '0' && *it <= '9')) {
    throw std::runtime_error("Expect number in happiness value.");
  }

  int happiness = 0;
  while (it != end && *it >= '0' && *it <= '9') {
    happiness *= 10;
    happiness += (*it - '0');
    it++;
  }
  if (neg) {
    happiness *= -1;
  }
  return happiness;
}

inline void expectStr(std::string_view::iterator& it,
                      const std::string_view::iterator& end,
                      const std::string_view& expected) {
  std::string_view str(it, end);
  if (!str.starts_with(expected)) {
    throw std::runtime_error(std::format("Expected \"{}\".", expected));
  }
  it += expected.size();
}

inline void parseLine(std::string_view::iterator& it,
                      const std::string_view::iterator& end,
                      DinnerTable& table) {
  if (it == end) return;
  int a = parseGuest(it, end, table);
  expectStr(it, end, " would ");
  int happiness = parseHappiness(it, end, table);
  expectStr(it, end, " happiness units by sitting next to ");
  int b = parseGuest(it, end, table);
  expectStr(it, end, ".");
  table.happiness[{a, b}] += happiness;
  table.happiness[{b, a}] += happiness;
}

auto parse(const std::string_view& input) -> DinnerTable {
  DinnerTable table;
  std::string_view::iterator it = input.begin();
  while (true) {
    if (*it == '\n' || *it == '\r') {
      it++;
      continue;
    }
    if (it == input.end()) {
      break;
    }
    parseLine(it, input.end(), table);
  }
  return table;
}
}  // namespace Year2015::Day13