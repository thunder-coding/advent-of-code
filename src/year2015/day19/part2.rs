use std::{
  cmp::Reverse,
  collections::{BinaryHeap, HashSet},
};

use crate::year2015::day19::common::*;

pub fn part2(input: String) -> Result<String, String> {
  let (mappings, molecule) = parse(&input);
  let mappings = mappings
    .iter()
    .map(|(key, value)| {
      return (
        value.chars().rev().collect::<String>(),
        key.chars().rev().collect::<String>(),
      );
    })
    .collect::<Vec<_>>();
  let molecule = molecule.chars().rev().collect::<String>();

  let mut queue: BinaryHeap<(Reverse<usize>, String, usize)> = BinaryHeap::new();
  let mut set: HashSet<String> = HashSet::new();
  queue.push((Reverse(molecule.len()), molecule.clone(), 1));
  set.insert(molecule);

  loop {
    let (_, curr_molecule, iter) = queue.pop().unwrap();
    for (key, value) in mappings.clone() {
      for (beg, _) in curr_molecule.match_indices(&key) {
        let new_molecule = format!(
          "{}{}{}",
          &curr_molecule[0..beg],
          value,
          &curr_molecule[beg + key.len()..]
        );
        if new_molecule == "e" {
          return Ok(iter.to_string());
        }
        if !set.contains(&new_molecule) {
          queue.push((Reverse(new_molecule.len()), new_molecule.clone(), iter + 1));
          set.insert(new_molecule);
        }
      }
    }
    if queue.len() == 0 {
      return Err("Unable to calculate answer.".to_string());
    }
  }
}
