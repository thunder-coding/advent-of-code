#include "common.h"

#include <format>
#include <stdexcept>
#include <string>
#include <vector>

#include "../../helpers/parser.h"

namespace Year2015::Day16 {

inline void processCompound(Helpers::Parser& name, Helpers::Parser& value,
                            Sue& sue) {
  std::string_view name_ = name.get();
  if (name_ == "children")
    sue.children = value.eatNumber();
  else if (name_ == "cats")
    sue.cats = value.eatNumber();
  else if (name_ == "samoyeds")
    sue.samoyeds = value.eatNumber();
  else if (name_ == "pomeranians")
    sue.pomeranians = value.eatNumber();
  else if (name_ == "akitas")
    sue.akitas = value.eatNumber();
  else if (name_ == "vizslas")
    sue.vizslas = value.eatNumber();
  else if (name_ == "goldfish")
    sue.goldfish = value.eatNumber();
  else if (name_ == "trees")
    sue.trees = value.eatNumber();
  else if (name_ == "cars")
    sue.cars = value.eatNumber();
  else if (name_ == "perfumes")
    sue.perfumes = value.eatNumber();
  else
    throw std::runtime_error(
        std::format("Unknown property found \"{}\".", name_));
  value.expectEmpty();
}

auto parse(const std::string_view& input) -> std::vector<Sue> {
  std::vector<Sue> result;
  auto lines = Helpers::Parser(input).lines();
  for (int i = 1; i <= lines.size(); i++) {
    Sue sue;
    lines[i - 1].eatPrefix("Sue ");
    lines[i - 1].eatPrefix(std::to_string(i));
    lines[i - 1].eatPrefix(": ");
    for (auto& compound : lines[i - 1].split(", ")) {
      auto compound_info = compound.split(": ");
      if (compound_info.size() != 2) {
        throw std::runtime_error("Error parsing compount.");
      }
      processCompound(compound_info[0], compound_info[1], sue);
    }
    result.push_back(sue);
  }
  return result;
}
}  // namespace Year2015::Day16