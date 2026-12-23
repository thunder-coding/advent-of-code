use crate::year2015::day14::common::*;

pub fn part1(input: String) -> Result<String, String> {
  const DURATION: u32 = 2503;
  let mut max = u32::MIN;
  for reindeer in parse(&input)? {
    max = std::cmp::max(max, reindeer.calculate_pos(DURATION));
  }
  return Ok(max.to_string());
}
