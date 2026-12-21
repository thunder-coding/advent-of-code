use std::collections::BTreeMap;

pub struct Graph {
  pub city: BTreeMap<String, u16>,
  pub edges: BTreeMap<(u16, u16), u16>,
}

impl Graph {
  fn get_or_insert_city(&mut self, city: &str) -> u16 {
    if self.city.contains_key(&city.to_string()) {
      return *self.city.get(&city.to_string()).unwrap();
    }
    self.city.insert(city.to_string(), self.city.len() as u16);
    return (self.city.len() - 1) as u16;
  }
}

pub fn parse(input: &String) -> Result<Graph, String> {
  let mut graph = Graph {
    city: BTreeMap::new(),
    edges: BTreeMap::new(),
  };

  for line in input.lines() {
    if let Some((route, dist)) = line.split_once(" = ") {
      if let Some((a, b)) = route.split_once(" to ") {
        let a = graph.get_or_insert_city(a);
        let b = graph.get_or_insert_city(b);
        if let Ok(dist) = dist.parse::<u16>() {
          graph.edges.insert((a, b), dist);
          graph.edges.insert((b, a), dist);
        } else {
          return Err("Unable to parse distance in number.".to_string());
        }
      } else {
        return Err("Unable to parse cities From to To.".to_string());
      }
    } else {
      return Err("Unable to parse line, not found \" = \".".to_string());
    }
  }

  return Ok(graph);
}
