pub fn part2(input: String) -> Result<String, String> {
  const EGGNOG: u32 = 150;
  let mut containers = input
    .lines()
    .map(|a| a.parse::<u32>().map_err(|_| "Unable to parse number"))
    .into_iter()
    .collect::<Result<Vec<u32>, _>>()?;
  containers.sort();
  let mut ans: u32 = 0;
  let mut len: u32 = u32::MAX;
  fn dfs(ans: &mut u32, len: &mut u32, rem_cont: &[u32], mut rem_eggnog: u32, current_len: u32) {
    if rem_cont.len() == 0 {
      if rem_eggnog == 0 {
        if current_len < *len {
          *len = current_len;
          *ans = 0;
        }
        if current_len == *len {
          *ans += 1;
        }
      }
      return;
    }

    if rem_cont[0] <= rem_eggnog {
      rem_eggnog -= rem_cont[0];
      dfs(ans, len, &rem_cont[1..], rem_eggnog, current_len + 1);
      rem_eggnog += rem_cont[0];
    }
    dfs(ans, len, &rem_cont[1..], rem_eggnog, current_len);
  }
  dfs(&mut ans, &mut len, &containers, EGGNOG, 0);
  return Ok(ans.to_string());
}
