use crate::year2015::day18::common::*;

const ITERATIONS: u16 = 100;

fn turn_on_corners(lights: &mut Vec<Vec<(bool, bool)>>) {
  lights[0][0] = (true, true);
  lights[0][N - 1] = (true, true);
  lights[N - 1][N - 1] = (true, true);
  lights[N - 1][0] = (true, true);
}

pub fn part2(input: String) -> Result<String, String> {
  let mut lights = parse(&input)?;
  for _ in 0..ITERATIONS {
    turn_on_corners(&mut lights);
    simulate(&mut lights);
  }
  turn_on_corners(&mut lights);
  return Ok(count(&lights).to_string());
}
