pub fn parse(input: &String) -> Result<u64, String> {
  return input
    .parse::<u64>()
    .map_err(|_| "Unable to parse number".to_string());
}
