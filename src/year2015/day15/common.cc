#include "common.h"

#include <algorithm>
#include <cstdint>
#include <string_view>
#include <vector>

#include "../../helpers/parser.h"

namespace Year2015::Day15 {
Cookie::Cookie() : Ingredient("", 0, 0, 0, 0, 0) {};
Cookie Cookie::add_ingredient(const Ingredient& ingredient, int64_t count) {
  Cookie cookie = *this;
  cookie.capacity += ingredient.capacity * count;
  cookie.durability += ingredient.durability * count;
  cookie.flavor += ingredient.flavor * count;
  cookie.texture += ingredient.texture * count;
  cookie.calories += ingredient.calories * count;
  return cookie;
}
auto Cookie::normalize() -> Cookie {
  Cookie cookie = *this;
  cookie.capacity = std::max(cookie.capacity, static_cast<int64_t>(0));
  cookie.durability = std::max(cookie.durability, static_cast<int64_t>(0));
  cookie.flavor = std::max(cookie.flavor, static_cast<int64_t>(0));
  cookie.texture = std::max(cookie.texture, static_cast<int64_t>(0));
  cookie.calories = std::max(cookie.calories, static_cast<int64_t>(0));
  return cookie;
}
auto Cookie::get_score() -> int64_t {
  return this->capacity * this->durability * this->flavor * this->texture;
}

auto parse(const std::string_view& input) -> std::vector<Ingredient> {
  std::vector<Ingredient> ingredients = {};
  for (auto& line : Helpers::Parser(input).lines()) {
    const auto name = line.eatTill(':');

    line.eatPrefix(": capacity ");
    const auto capacity = line.eatSignedNumber();

    line.eatPrefix(", durability ");
    const auto durability = line.eatSignedNumber();

    line.eatPrefix(", flavor ");
    const auto flavor = line.eatSignedNumber();

    line.eatPrefix(", texture ");
    const auto texture = line.eatSignedNumber();

    line.eatPrefix(", calories ");
    const auto calories = line.eatSignedNumber();

    line.expectEmpty();

    ingredients.emplace_back(name, capacity, durability, flavor, texture,
                             calories);
  }
  return ingredients;
}
}  // namespace Year2015::Day15