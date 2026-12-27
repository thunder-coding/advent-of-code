#include <format>
#include <string>
#include <unordered_set>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day19 {

auto Part1(const std::string& input) -> std::string {
  const auto& [mappings, molecule] = parse(input);
  std::unordered_set<std::string> set;

  for (const auto& [key, value] : mappings) {
    for (auto it = 0; it != molecule.size(); it++) {
      auto find = molecule.find(key, it);
      if (find == std::string::npos) {
        continue;
      }
      std::string new_molecule =
          std::format("{}{}{}", molecule.substr(0, find), value,
                      molecule.substr(find + key.size()));
      set.insert(new_molecule);
    }
  }
  return std::to_string(set.size());
}
}  // namespace Year2015::Day19