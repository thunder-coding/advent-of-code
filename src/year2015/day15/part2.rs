use crate::year2015::day15::common::*;

pub fn part2(input: String) -> Result<String, String> {
  let ingredients = parse(&input)?;

  fn dfs(cookie: Cookie, ingredients: &[Ingredient], remaining_ingredients_count: i64) -> i64 {
    if ingredients.len() == 0 {
      if cookie._inner.calories != 500 {
        return 0;
      }
      return cookie.clone().normalize().get_score();
    }
    // We have no choice but to give the last ingredient whatever is left
    if ingredients.len() == 1 {
      return dfs(
        cookie
          .clone()
          .add_ingredient(&ingredients[0], remaining_ingredients_count),
        &ingredients[1..],
        0,
      );
    }
    let mut max_score = i64::MIN;
    for ingredient_count in 0..=remaining_ingredients_count {
      max_score = std::cmp::max(
        max_score,
        dfs(
          cookie
            .clone()
            .add_ingredient(&ingredients[0], ingredient_count),
          &ingredients[1..],
          remaining_ingredients_count - ingredient_count,
        ),
      );
    }
    return max_score;
  }

  return Ok(dfs(Cookie::new(), &ingredients, INGREDIENT_COUNT).to_string());
}
