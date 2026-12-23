use crate::year2015::day16::common::*;

pub fn part2(input: String) -> Result<String, String> {
  let sues = parse(&input)?;
  let filtered: Vec<_> = sues
    .iter()
    .enumerate()
    .map(|(a, b)| (a + 1, b))
    .filter(|(_, aunt)| {
      for (key, value) in aunt.iter() {
        if ["cats", "trees"].contains(&key.as_str()) {
          if *TARGET_SUE.get(key).unwrap_or(&i16::MIN) >= *value {
            return false;
          }
        } else if ["pomeranians", "goldfish"].contains(&key.as_str()) {
          if *TARGET_SUE.get(key).unwrap_or(&i16::MAX) <= *value {
            return false;
          }
        } else if *TARGET_SUE.get(key).unwrap_or(&i16::MIN) != *value {
          return false;
        }
      }
      return true;
    })
    .collect();
  if filtered.len() != 1 {
    return Err(format!(
      "Expected only one filtered output, found {}",
      filtered.len()
    ));
  }
  return Ok(filtered[0].0.to_string());
}
