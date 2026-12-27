pub fn parse(input: &String) -> (Vec<(String, String)>, String) {
  let mut mappings: Vec<(String, String)> = Vec::new();
  let mut molecule = String::new();
  for line in input.lines() {
    if let Some((a, b)) = line.split_once(" => ") {
      mappings.push((a.to_string(), b.to_string()));
    } else if line.is_empty() {
    } else {
      molecule = line.to_string();
    }
  }
  return (mappings, molecule);
}
