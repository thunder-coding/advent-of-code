#ifndef ADVENT_OF_CODE_YEAR2015_DAY15_COMMON_H
#define ADVENT_OF_CODE_YEAR2015_DAY15_COMMON_H

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
namespace Year2015::Day15 {
constexpr int64_t kIngredientCount = 100;
struct Ingredient {
  std::string name;
  int64_t capacity;
  int64_t durability;
  int64_t flavor;
  int64_t texture;
  int64_t calories;
};

struct Cookie : Ingredient {
  Cookie();
  Cookie add_ingredient(const Ingredient& ingredient, int64_t count);
  Cookie normalize();
  auto get_score() -> int64_t;
};

auto parse(const std::string_view& input) -> std::vector<Ingredient>;
}  // namespace Year2015::Day15

#endif