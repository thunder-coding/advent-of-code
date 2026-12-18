enum Operation {
  TurnOn,
  TurnOff,
  Toggle,
}

pub fn part1(input: String) -> Result<String, String> {
  let mut lights = vec![[0; 1000]; 1000];
  for line in input.lines() {
    let (op, rest) = if let Some(rest) = line.strip_prefix("turn on ") {
      (Operation::TurnOn, rest)
    } else if let Some(rest) = line.strip_prefix("turn off ") {
      (Operation::TurnOff, rest)
    } else if let Some(rest) = line.strip_prefix("toggle ") {
      (Operation::Toggle, rest)
    } else {
      return Err(format!("Unknown operation."));
    };

    const parse_coord: fn(&str) -> Result<(i16, i16), String> = |coord| {
      if let Some((x, y)) = coord.split_once(",") {
        let x: i16 = x.parse().expect("coordinate must be an integer");
        let y: i16 = y.parse().expect("coordinate must be an integer");
        Ok((x, y))
      } else {
        Err("Error parsing coordinates".to_string())
      }
    };

    let split = rest.split_once(" through ");
    split.expect("Error parsing instruction.");

    let (p1, p2) = split.unwrap();
    let p1 = parse_coord(p1).unwrap();
    let p2 = parse_coord(p2).unwrap();

    let (x1, x2) = (std::cmp::min(p1.0, p2.0), std::cmp::max(p1.0, p2.0));
    let (y1, y2) = (std::cmp::min(p1.1, p2.1), std::cmp::max(p1.1, p2.1));

    match op {
      Operation::TurnOn => {
        for x in x1..x2 + 1 {
          for y in y1..y2 + 1 {
            lights[x as usize][y as usize] = 1;
          }
        }
      }
      Operation::TurnOff => {
        for x in x1..x2 + 1 {
          for y in y1..y2 + 1 {
            lights[x as usize][y as usize] = 0;
          }
        }
      }
      Operation::Toggle => {
        for x in x1..x2 + 1 {
          for y in y1..y2 + 1 {
            if lights[x as usize][y as usize] != 0 {
              lights[x as usize][y as usize] = 0;
            } else {
              lights[x as usize][y as usize] = 1;
            }
          }
        }
      }
    }
  }

  let mut ans: u32 = 0;
  for x in 0..lights.len() {
    for y in 0..lights[x].len() {
      ans += lights[x][y];
    }
  }
  return Ok(ans.to_string());
}
