#include <algorithm>
#include <limits>
#include <string>
#include <vector>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day09 {

auto Part1(const std::string& input) -> std::string {
  auto graph = parse(input);

  std::vector<int> count(graph.city.size(), 0);
  for (int i = 0; i < count.size(); i++) {
    count[i] = i;
  }

  int ans = std::numeric_limits<int>::max();

  do {
    int currentAns = 0;
    for (int i = 0; i + 1 < count.size(); i++) {
      currentAns += graph.edges[{count[i], count[i + 1]}];
    }
    ans = std::min(ans, currentAns);
  } while (std::next_permutation(count.begin(), count.end()));

  return std::to_string(ans);
}
}  // namespace Year2015::Day09