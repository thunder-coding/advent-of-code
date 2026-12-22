#include <algorithm>
#include <limits>
#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day13 {

auto Part1(const std::string& input) -> std::string {
  auto table = parse(input);
  Order order(table.guests.size());

  int happiness = std::numeric_limits<int>::min();

  do {
    int current_happinesss = table.totalHappiness(order);
    happiness = std::max(happiness, current_happinesss);
  } while (order.next());

  return std::to_string(happiness);
}
}  // namespace Year2015::Day13