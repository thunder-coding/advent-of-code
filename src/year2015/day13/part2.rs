use crate::year2015::day13::common::*;

pub fn part2(input: String) -> Result<String, String> {
  let table = DinnerTable::new(&input)?;
  let mut order = Order::new(table.guests.len() + 1);

  let mut happiness = i64::MIN;

  loop {
    let current_happiness = table.total_happiness(&order);
    happiness = std::cmp::max(happiness, current_happiness);
    if !order.next() {
      break;
    }
  }
  return Ok(happiness.to_string());
}
