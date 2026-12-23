#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <string>

#include "../solutions.h"
#include "common.h"

namespace Year2015::Day15 {

auto Part2(const std::string& input) -> std::string {
  const auto ingredients = parse(input);

  auto dfs = [](this const auto& dfs, Cookie cookie,
                std::span<const Ingredient> ingredients,
                int64_t remaining_ingredients_count) -> int64_t {
    if (ingredients.size() == 0) {
      if (cookie.calories != 500) {
        return 0;
      }
      return cookie.normalize().get_score();
    }

    if (ingredients.size() == 1) {
      return dfs(
          cookie.add_ingredient(ingredients[0], remaining_ingredients_count),
          ingredients.subspan(1), 0);
    }

    int64_t max_score = std::numeric_limits<int64_t>::min();

    for (int64_t ingredient_count = 0;
         ingredient_count <= remaining_ingredients_count; ingredient_count++) {
      max_score =
          std::max(max_score,
                   dfs(cookie.add_ingredient(ingredients[0], ingredient_count),
                       ingredients.subspan(1),
                       remaining_ingredients_count - ingredient_count));
    }
    return max_score;
  };
  return std::to_string(dfs(Cookie(),
                            std::span(ingredients.data(), ingredients.size()),
                            kIngredientCount));
}
}  // namespace Year2015::Day15