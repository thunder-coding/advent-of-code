#[inline]
fn produce(curr: u8, count: usize) -> String {
  return count.to_string() + &char::from(curr).to_string();
}

#[inline]
fn iter(input: &String) -> String {
  let mut ans = String::new();
  let mut curr = b'\0';
  let mut count = 0;

  for c in input.bytes() {
    if c == b'\n' || c == b'\r' {
      break;
    }
    if curr == c {
      count += 1;
      continue;
    }
    if count != 0 {
      ans += &produce(curr, count);
    }
    curr = c;
    count = 1;
  }
  if count != 0 {
    ans += &produce(curr, count);
  }
  return ans;
}
pub fn part1(input: String) -> Result<String, String> {
  let mut ans = input;
  for _ in 0..40 {
    ans = iter(&ans);
  }
  return Ok(ans.len().to_string());
}
