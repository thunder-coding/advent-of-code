#include <algorithm>
#include <map>
#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day14 {

auto Part2(const std::string& input) -> std::string {
  constexpr auto duration = 2503;
  auto reindeers = parse(input);
  int maxScore = 0;
  std::map<std::string, int> scores;
  for (int time = 1; time <= duration; time++) {
    std::vector<Reindeer*> highScorers = {};
    int maxPos = 0;
    for (auto& reindeer : reindeers) {
      int currPos = reindeer.calculatePos(time);
      if (currPos > maxPos) {
        maxPos = currPos;
        highScorers.clear();
      }
      if (currPos == maxPos) {
        highScorers.push_back(&reindeer);
      }
    }
    for (auto* reindeer : highScorers) {
      scores[reindeer->name]++;
    }
  }
  for (const auto& [_, score] : scores) {
    maxScore = std::max(maxScore, score);
  }
  return std::to_string(maxScore);
}
}  // namespace Year2015::Day14