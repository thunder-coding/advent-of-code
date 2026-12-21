#include "common.h"

#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

namespace Year2015::Day09 {
inline void parseLine(std::string_view& in, Graph& graph) {
  size_t find;
  // From city
  find = in.find(' ');
  if (find == std::string_view::npos) {
    throw std::runtime_error("Expected city name followed by a space.");
  }
  std::string a = std::string(in.substr(0, find));

  // " to "
  in = in.substr(find);
  if (!in.starts_with(" to ")) {
    throw std::runtime_error("Unable to parse line, expected \" to \".");
  }
  in.remove_prefix(std::string_view(" to ").length());

  // To city
  find = in.find(' ');
  if (find == std::string_view::npos) {
    throw std::runtime_error("Expected city name followed by a space.");
  }
  std::string b = std::string(in.substr(0, find));

  in = in.substr(find);
  if (!in.starts_with(" = ")) {
    throw std::runtime_error("Unable to parse line, expected \" = \".");
  }
  in.remove_prefix(std::string_view(" = ").length());

  if (in.empty() || !std::isdigit(in[0])) {
    throw std::runtime_error("Expected distance in number.");
  }

  int dist = 0;
  while (!in.empty() && std::isdigit(in[0])) {
    dist *= 10;
    dist += (in[0] - '0');
    in.remove_prefix(1);
  }

  auto finda = graph.city.find(a);
  if (finda == graph.city.end()) {
    graph.city[a] = graph.city.size();
  }
  const auto aId = graph.city[a];

  auto findb = graph.city.find(b);
  if (findb == graph.city.end()) {
    graph.city[b] = graph.city.size();
  }
  const auto bId = graph.city[b];

  graph.edges[{aId, bId}] = dist;
  graph.edges[{bId, aId}] = dist;
}

auto parse(const std::string& input) -> Graph {
  Graph graph;
  std::string_view in(input.begin(), input.end());
  while (!in.empty()) {
    if (in[0] == '\n' || in[0] == '\r') {
      in.remove_prefix(1);
      continue;
    }
    parseLine(in, graph);
  }
  return graph;
}
}  // namespace Year2015::Day09