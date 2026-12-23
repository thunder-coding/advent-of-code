use std::collections::BTreeMap;

use crate::year2015::day14::common::*;

pub fn part2(input: String) -> Result<String, String> {
  const DURATION: u32 = 2503;
  let reindeers = parse(&input)?;
  let mut scores: BTreeMap<String, u32> = BTreeMap::new();
  for reindeer in reindeers.iter() {
    scores.insert(reindeer.name.clone(), 0);
  }
  for time in 1..=DURATION {
    let mut high_scorers: Vec<String> = Vec::new();
    let mut max_pos = 0;
    for reindeer in reindeers.iter() {
      let curr_pos = reindeer.calculate_pos(time);
      if curr_pos > max_pos {
        max_pos = curr_pos;
        high_scorers.clear();
      }
      if curr_pos == max_pos {
        high_scorers.push(reindeer.name.clone());
      }
    }
    for high_scorer in high_scorers {
      *scores.get_mut(&high_scorer).unwrap() += 1;
    }
  }
  let mut max_score = u32::MIN;
  for (_, score) in scores.iter() {
    max_score = std::cmp::max(max_score, *score);
  }
  return Ok(max_score.to_string());
}
