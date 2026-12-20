use crate::year2015::day07::parse::*;

pub fn part1(input: String) -> Result<String, String> {
  let graph = Graph::new(&parse(input).unwrap()).unwrap();
  return Ok(graph.compute("a".to_string()).unwrap().to_string());
}
