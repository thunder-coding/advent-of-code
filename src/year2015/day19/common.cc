#include "common.h"

#include <string>
#include <string_view>
#include <vector>

#include "../../helpers/parser.h"

namespace Year2015::Day19 {

auto parse(const std::string_view& input) -> Parsed {
  std::vector<Mapping> mapping;
  std::string molecule = "";
  for (const auto& line : Helpers::Parser(input).lines()) {
    const auto split = line.maybeSplitOnce(" => ");
    if (split.has_value()) {
      const auto& value = split.value();
      mapping.emplace_back(Mapping{.from = std::string(value[0].get()),
                                   .to = std::string(value[1].get())});
    } else if (line.isEmpty()) {
    } else {
      molecule = line.get();
    }
  }
  return Parsed{.mapping = mapping, .molecule = molecule};
}

}  // namespace Year2015::Day19