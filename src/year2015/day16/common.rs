use std::collections::BTreeMap;
use std::sync::LazyLock;

pub type Sue = BTreeMap<String, i16>;

pub fn parse(input: &String) -> Result<Vec<Sue>, String> {
  let mut sues: Vec<Sue> = Vec::new();

  for (i, line) in input.lines().enumerate() {
    let mut sue = Sue::new();
    for (key, value) in line
      .strip_prefix(&format!("Sue {}: ", i + 1))
      .ok_or("Unable to parse Sue number.")?
      .split(", ")
      .map(|p| {
        return p.split_once(": ").ok_or("Unable to parse property.");
      })
      .collect::<Result<Vec<_>, _>>()?
    {
      sue.insert(
        key.to_string(),
        value.parse::<i16>().map_err(|_| "Unable to parse number")?,
      );
    }
    sues.push(sue);
  }

  return Ok(sues);
}

pub const TARGET_SUE: LazyLock<Sue> = LazyLock::new(|| {
  Sue::from([
    ("children".to_string(), 3),
    ("cats".to_string(), 7),
    ("samoyeds".to_string(), 2),
    ("pomeranians".to_string(), 3),
    ("akitas".to_string(), 0),
    ("vizslas".to_string(), 0),
    ("goldfish".to_string(), 5),
    ("trees".to_string(), 3),
    ("cars".to_string(), 2),
    ("perfumes".to_string(), 1),
  ])
});
