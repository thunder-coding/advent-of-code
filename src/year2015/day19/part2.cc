#include <format>
#include <queue>
#include <ranges>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day19 {

auto Part2(const std::string& input) -> std::string {
  const auto& [mappings, molecule] = parse(input);
  const auto reverse_mappings =
      mappings | std::ranges::views::transform([](const Mapping& mapping) {
        return Mapping{
            .from = std::string(mapping.to.rbegin(), mapping.to.rend()),
            .to = std::string(mapping.from.rbegin(), mapping.from.rend()),
        };
      }) |
      std::ranges::to<std::vector>();
  std::string reversed_molecule(molecule.rbegin(), molecule.rend());

  std::unordered_set<std::string> visited;

  std::priority_queue<std::pair<std::string, int>,
                      std::vector<std::pair<std::string, int>>,
                      decltype([](const auto& l, const auto& r) {
                        // Reverse of length to sort ascending as per length of
                        // string
                        return l.first.size() > r.first.size();
                      })>
      queue;
  queue.emplace(reversed_molecule, 1);
  visited.emplace(reversed_molecule);

  while (true) {
    const auto [current_molecule, iter] = queue.top();
    queue.pop();
    for (const auto& [key, value] : reverse_mappings) {
      for (auto it = 0; it != current_molecule.size(); it++) {
        auto find = current_molecule.find(key, it);
        if (find == std::string::npos) {
          continue;
        }
        std::string new_molecule =
            std::format("{}{}{}", current_molecule.substr(0, find), value,
                        current_molecule.substr(find + key.size()));
        if (new_molecule == "e") {
          return std::to_string(iter);
        }
        if (!visited.contains(new_molecule)) {
          queue.emplace(new_molecule, iter + 1);
          visited.insert(new_molecule);
        }
      }
    }
    if (queue.size() == 0) {
      throw std::runtime_error("Unable to calculate answer.");
    }
  }
}
}  // namespace Year2015::Day19