use std::collections::BTreeMap;

pub const INGREDIENT_COUNT: i64 = 100;
#[derive(Debug, Clone)]
pub struct Ingredient {
  pub name: String,
  pub capacity: i64,
  pub durability: i64,
  pub flavor: i64,
  pub texture: i64,
  pub calories: i64,
}

pub fn parse(input: &String) -> Result<Vec<Ingredient>, String> {
  let mut ingredients: Vec<Ingredient> = Vec::new();
  for line in input.lines() {
    let mut ingredient = Ingredient {
      name: "".to_string(),
      capacity: 0,
      durability: 0,
      flavor: 0,
      texture: 0,
      calories: 0,
    };

    let mut map: BTreeMap<&str, &mut i64> = BTreeMap::from([
      ("capacity", &mut ingredient.capacity),
      ("durability", &mut ingredient.durability),
      ("flavor", &mut ingredient.flavor),
      ("texture", &mut ingredient.texture),
      ("calories", &mut ingredient.calories),
    ]);

    let (name, properties) = line.split_once(": ").ok_or("Unable to parse ingredient.")?;
    ingredient.name = name.to_string();
    for property in properties.split(", ") {
      let (key, value) = property.split_once(" ").ok_or("Unable to parse property")?;
      let value = value
        .parse::<i64>()
        .map_err(|_| format!("Unable to parse property value for key \"{}\".", key))?;
      let key = map
        .get_mut(key)
        .ok_or("Unknown property specified in input file")?;
      **key = value;
    }

    ingredients.push(ingredient);
  }
  return Ok(ingredients);
}

#[derive(Debug, Clone)]
pub struct Cookie {
  pub _inner: Ingredient,
}

impl Cookie {
  pub fn new() -> Cookie {
    return Cookie {
      _inner: Ingredient {
        name: "".to_string(),
        capacity: 0,
        durability: 0,
        flavor: 0,
        texture: 0,
        calories: 0,
      },
    };
  }

  fn add_(property: &mut i64, value: i64) {
    *property += value;
  }
  pub fn add_ingredient(mut self, ingredient: &Ingredient, count: i64) -> Cookie {
    Self::add_(&mut self._inner.capacity, ingredient.capacity * count);
    Self::add_(&mut self._inner.durability, ingredient.durability * count);
    Self::add_(&mut self._inner.flavor, ingredient.flavor * count);
    Self::add_(&mut self._inner.texture, ingredient.texture * count);
    Self::add_(&mut self._inner.calories, ingredient.calories * count);
    return self;
  }
  fn normalize_(property: &mut i64) {
    *property = std::cmp::max(*property, 0);
  }
  pub fn normalize(mut self) -> Cookie {
    Self::normalize_(&mut self._inner.capacity);
    Self::normalize_(&mut self._inner.durability);
    Self::normalize_(&mut self._inner.flavor);
    Self::normalize_(&mut self._inner.texture);
    Self::normalize_(&mut self._inner.calories);
    return self;
  }
  pub fn get_score(&self) -> i64 {
    return self._inner.capacity
      * self._inner.durability
      * self._inner.flavor
      * self._inner.texture;
  }
}
