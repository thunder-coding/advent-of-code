use std::{error::Error, sync::LazyLock};

use crate::year2015::day20::common::*;

const MAXN: usize = 3_600_000;

#[inline(always)]
fn make_spf() -> Vec<u64> {
  let mut spf: Vec<u64> = Vec::new();
  spf.resize(MAXN + 1, 0);
  let mut i: usize = 0;
  while i <= MAXN {
    spf[i] = i as u64;
    i += 1;
  }
  i = 2;
  while i * i <= MAXN {
    if spf[i] as usize == i {
      let mut j = i * i;
      while j <= MAXN {
        if spf[j] as usize == j {
          spf[j] = i as u64;
        }
        j += i;
      }
    }
    i += 1;
  }
  return spf;
}

#[inline(always)]
pub fn sum_of_factors(mut N: u64, spf: &Vec<u64>) -> u64 {
  let mut tot: u64 = 1;
  while N > 1 {
    let p = spf[N as usize];
    let mut s = 1;
    let mut ps = 1;
    while N % p == 0 {
      N /= p;
      ps *= p;
      s += ps;
    }
    tot *= s;
  }
  return tot;
}

pub fn part1(input: String) -> Result<String, String> {
  let SPF = make_spf();
  let N = parse(&input)? / 10;
  for ans in 0..=N {
    if sum_of_factors(ans, &SPF) >= N {
      return Ok(ans.to_string());
    }
  }
  unreachable!();
}
