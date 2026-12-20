use std::collections::BTreeMap;

use crate::year2015::day07::parse::Connection::StaleConnection;

#[derive(Clone)]
pub enum BinaryOperation {
  And,
  Or,
  Lshift,
  Rshift,
}

#[derive(Clone)]
pub enum Signal {
  Raw(u16),
  Wire(String),
}

#[derive(Clone)]
pub struct BinaryConnection {
  a: Signal,
  b: Signal,
  op: BinaryOperation,
  dest: String,
}

#[derive(Clone)]
pub enum UnaryOperation {
  Copy,
  Not,
}

#[derive(Clone)]
pub struct UnaryConnection {
  pub a: Signal,
  pub op: UnaryOperation,
  pub dest: String,
}

#[derive(Clone)]
pub enum Connection {
  Binary(BinaryConnection),
  Unary(UnaryConnection),
  StaleConnection(),
}

fn parseSignal(input: &str) -> Result<Signal, String> {
  if input.is_empty() {
    return Err("expected signal, found nothing.".to_string());
  }

  if input.chars().nth(0).unwrap() >= '0' && input.chars().nth(0).unwrap() <= '9' {
    let mut res: u32 = 0;
    for c in input.chars() {
      if !(c >= '0' && c <= '9') {
        return Err("Error parsing raw signal, found non-numeric character".to_string());
      }
      res *= 10;
      res += (c as u32 - '0' as u32);
      if res > u16::MAX as u32 {
        return Err("Raw signal going out of u16 range".to_string());
      }
    }
    return Ok(Signal::Raw(res as u16));
  }

  if input.chars().nth(0).unwrap() >= 'a' && input.chars().nth(0).unwrap() <= 'z' {
    for c in input.chars() {
      if !(c >= 'a' && c <= 'z') {
        return Err("Error parsing raw signal, found non-numeric character".to_string());
      }
    }
    return Ok(Signal::Wire(input.to_string()));
  }

  return Err("Unable to parse signal".to_string());
}

pub fn parse(input: String) -> Result<Vec<Connection>, String> {
  let mut connections: Vec<Connection> = Vec::new();
  for line in input.lines() {
    if line.is_empty() {
      continue;
    }

    let (source, dest) = line.split_once(" -> ").unwrap();
    let dest = parseSignal(dest);
    let dest = match dest.unwrap() {
      Signal::Wire(wire) => Ok(wire),
      _ => Err("Destination should be a wire.".to_string()),
    };
    let dest = dest.unwrap();

    if source.starts_with("NOT ") {
      let a = source.strip_prefix("NOT ").unwrap();
      let a = parseSignal(a);
      connections.push(Connection::Unary(UnaryConnection {
        a: a.unwrap(),
        op: UnaryOperation::Not,
        dest: dest,
      }));
      continue;
    }

    let a: Signal;
    let b: Signal;
    let op: BinaryOperation;
    if let Some((x, y)) = source.split_once(" AND ") {
      a = parseSignal(x).unwrap();
      b = parseSignal(y).unwrap();
      op = BinaryOperation::And;
    } else if let Some((x, y)) = source.split_once(" OR ") {
      a = parseSignal(x).unwrap();
      b = parseSignal(y).unwrap();
      op = BinaryOperation::Or;
    } else if let Some((x, y)) = source.split_once(" LSHIFT ") {
      a = parseSignal(x).unwrap();
      b = parseSignal(y).unwrap();
      op = BinaryOperation::Lshift;
    } else if let Some((x, y)) = source.split_once(" RSHIFT ") {
      a = parseSignal(x).unwrap();
      b = parseSignal(y).unwrap();
      op = BinaryOperation::Rshift;
    } else {
      let a = parseSignal(source);
      connections.push(Connection::Unary(UnaryConnection {
        a: a.unwrap(),
        op: UnaryOperation::Copy,
        dest: dest,
      }));
      continue;
    }

    connections.push(Connection::Binary(BinaryConnection { a, b, op, dest }))
  }
  return Ok(connections);
}

pub struct Graph {
  pub wires: BTreeMap<String, Connection>,
}

impl Graph {
  fn insert_maybe_wire(&mut self, signal: Signal) {
    match signal {
      Signal::Wire(wire) => {
        if !self.wires.contains_key(&wire) {
          self.wires.insert(wire, StaleConnection());
        }
      }
      _ => {}
    }
  }
  pub fn new(connections: &Vec<Connection>) -> Result<Graph, String> {
    let mut graph = Graph {
      wires: BTreeMap::new(),
    };
    for connection in connections {
      match connection {
        Connection::Binary(binary) => {
          graph.insert_maybe_wire(binary.a.clone());
          graph.insert_maybe_wire(binary.b.clone());
          graph
            .wires
            .insert(binary.dest.clone(), Connection::Binary(binary.clone()));
        }
        Connection::Unary(unary) => {
          graph.insert_maybe_wire(unary.a.clone());
          graph
            .wires
            .insert(unary.dest.clone(), Connection::Unary(unary.clone()));
        }
        StaleConnection() => {
          return Err("Wires should not have a stale connection.".to_string());
        }
      }
    }
    return Ok(graph);
  }

  #[inline(always)]
  fn compute_signal(
    &self,
    signal: Signal,
    precomp: &mut BTreeMap<String, u16>,
  ) -> Result<u16, String> {
    match signal {
      Signal::Raw(raw) => {
        return Ok(raw);
      }
      Signal::Wire(wire) => {
        return self.compute_with_precomp(wire, precomp);
      }
    }
  }

  #[inline(always)]
  fn compute_with_precomp(
    &self,
    wire: String,
    precomp: &mut BTreeMap<String, u16>,
  ) -> Result<u16, String> {
    if precomp.contains_key(&wire) {
      return Ok(*precomp.get(&wire).unwrap());
    }
    if !self.wires.contains_key(&wire) {
      return Err("The requested wire isn't declared in the input.".to_string());
    }
    match self.wires.get(&wire) {
      Some(Connection::Binary(binary)) => {
        let a = self.compute_signal(binary.a.clone(), precomp).unwrap();
        let b = self.compute_signal(binary.b.clone(), precomp).unwrap();
        let res = match binary.op {
          BinaryOperation::And => a & b,
          BinaryOperation::Or => a | b,
          BinaryOperation::Lshift => a << b,
          BinaryOperation::Rshift => a >> b,
        };

        precomp.insert(wire, res);
        return Ok(res);
      }
      Some(Connection::Unary(unary)) => {
        let a = self.compute_signal(unary.a.clone(), precomp).unwrap();
        let res = match unary.op {
          UnaryOperation::Copy => a,
          UnaryOperation::Not => !a,
        };
        precomp.insert(wire, res);
        return Ok(res);
      }
      Some(Connection::StaleConnection()) => {
        return Err("Found stale connections when computing values for wire".to_string());
      }
      None => {
        return Err("Requested wire not found in the input".to_string());
      }
    }
  }
  pub fn compute(&self, wire: String) -> Result<u16, String> {
    let mut precomp: BTreeMap<String, u16> = BTreeMap::new();
    return self.compute_with_precomp(wire, &mut precomp);
  }
}
