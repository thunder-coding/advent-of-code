use crate::year2015::day20::common::*;

fn delivered_presents(N: u64) -> u64 {
  let mut tot: u64 = 0;
  for k in 1..=50 as u64 {
    if N % k == 0 {
      tot += N / k;
    }
  }
  return 11 * tot;
}

pub fn part2(input: String) -> Result<String, String> {
  let N = parse(&input)?;
  // H_N = 1/1 + 1/2 + ... + 1/N
  // H_50 = 4.499205338329423
  // H_50 * 11 = 49.49125872162365
  // So safe lower bound is N / 50
  for i in (N / 50)..u64::MAX {
    if delivered_presents(i) >= N {
      return Ok(i.to_string());
    }
  }
  unreachable!()
}
