pub struct Reindeer {
  pub name: String,
  pub fly_speed: u32,
  pub fly_time: u32,
  pub rest_time: u32,
}

impl Reindeer {
  pub fn calculate_pos(&self, time: u32) -> u32 {
    let mut pos: u32 = 0;
    let ply = self.fly_time + self.rest_time;
    let count = (time / ply);
    pos += count * self.fly_speed * self.fly_time;
    pos += std::cmp::min(time - count * ply, self.fly_time) * self.fly_speed;
    return pos;
  }
}
pub fn parse(input: &String) -> Result<Vec<Reindeer>, String> {
  let mut reindeers: Vec<Reindeer> = Vec::new();
  for mut line in input.lines() {
    let (name, other) = line
      .split_once(" ")
      .ok_or("Unable to parse reindeer name")?;
    line = other;
    line = line
      .strip_prefix("can fly ")
      .ok_or("Expected \" can fly \" after name.")?;
    let (fly_speed, other) = line.split_once(" ").ok_or("Unable to get speed.")?;
    line = other;
    let fly_speed = fly_speed
      .parse::<u32>()
      .map_err(|_| "Unable to parse speed.")?;
    line = line
      .strip_prefix("km/s for ")
      .ok_or("Expected \" km/s for \" after speed.")?;
    let (fly_duration, other) = line.split_once(" ").ok_or("Unable to get fly time.")?;
    let fly_time = fly_duration
      .parse::<u32>()
      .map_err(|_| "Unable to parse fly duration")?;
    line = other;
    line = line
      .strip_prefix("seconds, but then must rest for ")
      .ok_or("Expected \" seconds, but then must rest for \"")?;
    let (rest_duration, other) = line.split_once(" ").ok_or("Unable to get rest duration.")?;
    line = other;
    let rest_time = rest_duration
      .parse::<u32>()
      .map_err(|_| "Unable to parse rest duration.")?;
    if line != "seconds." {
      return Err("Error parsing expected \" seconds.\" at the end".to_string());
    }

    reindeers.push(Reindeer {
      name: name.to_string(),
      fly_speed,
      fly_time,
      rest_time,
    });
  }
  return Ok(reindeers);
}
