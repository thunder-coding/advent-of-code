use crate::helpers::vec::next_permutation;
use crate::year2015::day09::common::*;

pub fn part2(input: String) -> Result<String, String> {
  let graph = parse(&input)?;
  let mut order: Vec<u16> = Vec::new();
  for i in 0..graph.city.len() {
    order.push(i as u16);
  }
  let mut ans = u16::MIN;
  loop {
    let mut curr_ans = 0;
    for pair in order.windows(2) {
      curr_ans += graph
        .edges
        .get(&(pair[0], pair[1]))
        .ok_or("Pair not found in graph.".to_string())?;
    }
    ans = std::cmp::max(ans, curr_ans);
    if !next_permutation(&mut order) {
      break;
    }
  }
  return Ok(ans.to_string());
}
