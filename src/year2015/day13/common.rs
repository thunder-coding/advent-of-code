use std::collections::BTreeMap;

use crate::helpers::vec::next_permutation;

pub struct Order(Vec<usize>);
impl Order {
  pub fn inner(&self) -> &Vec<usize> {
    return &self.0;
  }
  pub fn inner_mut(&mut self) -> &mut Vec<usize> {
    return &mut self.0;
  }

  pub fn new(n: usize) -> Order {
    return Order((0..n).collect());
  }

  pub fn next(&mut self) -> bool {
    let vec = &mut self.inner_mut();
    return next_permutation(&mut vec[1..]);
  }
}

pub struct DinnerTable {
  pub guests: BTreeMap<String, usize>,
  pub happiness: BTreeMap<(usize, usize), i64>,
}

impl DinnerTable {
  pub fn total_happiness(&self, order: &Order) -> i64 {
    let order = order.inner();
    let mut total: i64 = 0;
    for (a, b) in order.iter().zip(order.iter().cycle().skip(1)) {
      if self.happiness.contains_key(&(*a, *b)) {
        total += *self.happiness.get(&(*a, *b)).unwrap();
      }
    }
    return total;
  }

  #[inline(always)]
  fn parse_guest(&mut self, line: &mut &str) -> Result<usize, String> {
    let (guest, other) = line.split_once(" ").ok_or("Unable to parse guest.")?;
    *line = other;
    if !self.guests.contains_key(guest) {
      self.guests.insert(guest.to_string(), self.guests.len());
    }
    return Ok(*self.guests.get(guest).unwrap());
  }

  #[inline(always)]
  fn parse_happiness(&mut self, line: &mut &str) -> Result<i64, String> {
    let gain = line.strip_prefix("gain ");
    let lose = line.strip_prefix("lose ");
    let neg: bool;
    if gain.is_some() {
      *line = gain.unwrap();
      neg = false;
    } else if lose.is_some() {
      *line = lose.unwrap();
      neg = true;
    } else {
      return Err("Unable to parse happiness, expected either \"gain\" or \"lose\"".to_string());
    }

    let (num, rest) = line
      .split_once(" ")
      .ok_or("Unable to parse number".to_string())?;
    let mut num = num
      .parse::<i64>()
      .map_err(|_| "Unable to parse number".to_string())?;
    *line = rest;

    if neg {
      num *= -1;
    }
    return Ok(num);
  }

  #[inline(always)]
  fn expect_str(&mut self, line: &mut &str, expected: &str) -> Result<(), String> {
    *line = line
      .strip_prefix(expected)
      .ok_or(format!("Expected \"{}\".", expected))?;
    return Ok(());
  }

  fn add_happiness(&mut self, a: usize, b: usize, happiness: i64) {
    if !self.happiness.contains_key(&(a, b)) {
      self.happiness.insert((a, b), 0);
    }
    *self.happiness.get_mut(&(a, b)).unwrap() += happiness;
  }

  #[inline(always)]
  fn parse_line(&mut self, line: &mut &str) -> Result<(), String> {
    let a = self.parse_guest(line)?;
    self.expect_str(line, "would ")?;
    let happiness = self.parse_happiness(line)?;
    self.expect_str(line, "happiness units by sitting next to ")?;
    let b = self.parse_guest(line)?;
    if !line.is_empty() {
      return Err("Expected end of line after parsing everything".to_string());
    }

    self.add_happiness(a, b, happiness);
    self.add_happiness(b, a, happiness);
    return Ok(());
  }

  pub fn new(input: &String) -> Result<DinnerTable, String> {
    let mut table = DinnerTable {
      guests: BTreeMap::new(),
      happiness: BTreeMap::new(),
    };
    // Make parsing easier for guest.
    // I know this is fucking insane and stupid. But I'm tired of two implementations right now so I
    // just want to cut this corner
    let input = input.replace(".", " ");
    for mut line in input.lines() {
      table.parse_line(&mut line)?;
    }
    return Ok(table);
  }
}
