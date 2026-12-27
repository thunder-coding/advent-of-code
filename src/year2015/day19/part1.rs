use std::collections::HashSet;

use crate::year2015::day19::common::*;

pub fn part1(input: String) -> Result<String, String> {
  let (mappings, molecule) = parse(&input);

  let mut set: HashSet<String> = HashSet::new();

  for (key, value) in mappings {
    for (beg, _) in molecule.match_indices(&key) {
      set.insert(format!(
        "{}{}{}",
        &molecule[0..beg],
        value,
        &molecule[beg + key.len()..]
      ));
    }
  }
  return Ok(set.len().to_string());
}
