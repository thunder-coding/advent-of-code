#include <string>

#include "../solutions.h"
#include "parse.h"

auto Year2015::Day07::Part2(const std::string& input) -> std::string {
  const auto connections = parse(input);
  Graph graph(connections);
  auto b = graph.wires.find("b");
  b->second.unary.raw = graph.compute("a");
  b->second.unary.type = SignalType::Raw;
  b->second.type = ConnectionType::Joint;
  return std::to_string(graph.compute("a"));
}