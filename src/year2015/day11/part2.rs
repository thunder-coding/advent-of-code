use crate::year2015::day11::common::*;

pub fn part2(input: String) -> Result<String, String> {
  let mut password = get_password(&input)?;
  let mut i = 0;
  loop {
    if is_valid_password(&password) {
      i += 1;
      if i == 2 {
        return Ok(password);
      }
    }
    next_password(&mut password);
  }
}
