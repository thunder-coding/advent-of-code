#include <string>

#include "../solutions.h"
#include "parse.h"

auto Year2015::Day07::Part1(const std::string& input) -> std::string {
  const auto connections = parse(input);
  Graph graph(connections);
  return std::to_string(graph.compute("a"));
}