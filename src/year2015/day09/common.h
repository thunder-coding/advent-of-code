#ifndef ADVENT_OF_CODE_YEAR2015_DAY09_PARSE_H
#define ADVENT_OF_CODE_YEAR2015_DAY09_PARSE_H

#include <map>
#include <string>
namespace Year2015::Day09 {

struct Edge {
  int a, b;
  int dist;
};

struct Graph {
  std::map<std::string, int> city;
  std::map<std::pair<int, int>, int> edges;
};

auto parse(const std::string& input) -> Graph;

}  // namespace Year2015::Day09

#endif