pub const N: usize = 100;
pub fn parse(input: &String) -> Result<Vec<Vec<(bool, bool)>>, String> {
  return input
    .lines()
    .enumerate()
    .map(|(a, b)| (a + 1, b))
    .map(|(i, line)| -> Result<Vec<(bool, bool)>, String> {
      return line
        .as_bytes()
        .iter()
        .map(|b| -> Result<(bool, bool), String> {
          match b {
            b'#' => Ok((true, false)),
            b'.' => Ok((false, false)),
            _ => Err(format!(
              "Invalid character '{}' in line {}.",
              b.to_string(),
              i
            )),
          }
        })
        .collect::<Result<Vec<(bool, bool)>, String>>()
        .and_then(|line| {
          if line.len() != N {
            return Err(format!(
              "Line {} should be of length {}, found {}.",
              i,
              N,
              line.len()
            ));
          }
          return Ok(line);
        });
    })
    .collect::<Result<Vec<Vec<(bool, bool)>>, String>>()
    .and_then(|lines| {
      if lines.len() == N {
        return Ok(lines);
      } else {
        return Err(format!("Expected {} lines, found {}.", N, lines.len()));
      }
    });
}

#[inline(always)]
fn count_proximity(lights: &Vec<Vec<(bool, bool)>>, x: isize, y: isize) -> u16 {
  let mut c = 0;
  for xi in std::cmp::max(x - 1, 0)..=std::cmp::min(x + 1, (N - 1) as isize) {
    for yi in std::cmp::max(y - 1, 0)..=std::cmp::min(y + 1, (N - 1) as isize) {
      if x == xi && y == yi {
        continue;
      }
      if lights[xi as usize][yi as usize].0 {
        c += 1;
      }
    }
  }
  return c;
}

pub fn simulate(lights: &mut Vec<Vec<(bool, bool)>>) {
  for x in 0..N {
    for y in 0..N {
      lights[x][y].1 = if lights[x][y].0 {
        match count_proximity(&lights, x as isize, y as isize) {
          2 | 3 => true,
          _ => false,
        }
      } else {
        match count_proximity(&lights, x as isize, y as isize) {
          3 => true,
          _ => false,
        }
      }
    }
  }

  for x in 0..N {
    for y in 0..N {
      lights[x][y].0 = lights[x][y].1;
    }
  }
}

pub fn count(lights: &Vec<Vec<(bool, bool)>>) -> u16 {
  let mut c = 0;
  for x in 0..N {
    for y in 0..N {
      if lights[x][y].0 {
        c += 1;
      }
    }
  }
  return c;
}
