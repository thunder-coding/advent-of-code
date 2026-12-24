use crate::year2015::day18::common::*;

const ITERATIONS: u16 = 100;

pub fn part1(input: String) -> Result<String, String> {
  let mut lights = parse(&input)?;
  for _ in 0..ITERATIONS {
    simulate(&mut lights);
  }
  return Ok(count(&lights).to_string());
}
