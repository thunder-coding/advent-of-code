pub fn part1(input: String) -> Result<String, String> {
  const EGGNOG: u32 = 150;
  let mut containers = input
    .lines()
    .map(|a| a.parse::<u32>().map_err(|_| "Unable to parse number"))
    .into_iter()
    .collect::<Result<Vec<u32>, _>>()?;
  containers.sort();
  let mut ans: u32 = 0;
  fn dfs(ans: &mut u32, rem_cont: &[u32], mut rem_eggnog: u32) {
    if rem_cont.len() == 0 {
      if rem_eggnog == 0 {
        *ans += 1;
      }
      return;
    }

    if rem_cont[0] <= rem_eggnog {
      rem_eggnog -= rem_cont[0];
      dfs(ans, &rem_cont[1..], rem_eggnog);
      rem_eggnog += rem_cont[0];
    }
    dfs(ans, &rem_cont[1..], rem_eggnog);
  }
  dfs(&mut ans, &containers, EGGNOG);
  return Ok(ans.to_string());
}
