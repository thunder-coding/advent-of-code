use crate::year2015::day11::common::*;

pub fn part1(input: String) -> Result<String, String> {
  let mut password = get_password(&input)?;
  loop {
    if is_valid_password(&password) {
      return Ok(password);
    }
    next_password(&mut password);
  }
}
