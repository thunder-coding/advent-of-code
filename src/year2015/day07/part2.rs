use crate::year2015::day07::parse::*;

pub fn part2(input: String) -> Result<String, String> {
  let mut graph = Graph::new(&parse(input).unwrap()).unwrap();
  let res = graph.compute("a".to_string()).unwrap();
  graph.wires.insert(
    "b".to_string(),
    Connection::Unary(UnaryConnection {
      a: Signal::Raw(res),
      op: UnaryOperation::Copy,
      dest: "b".to_string(),
    }),
  );
  return Ok(graph.compute("a".to_string()).unwrap().to_string());
}
