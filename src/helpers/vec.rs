pub fn next_permutation<T: PartialOrd>(vec: &mut Vec<T>) -> bool {
  if let Some(i) = vec.windows(2).rposition(|w| w[0] < w[1]) {
    let j = vec[i + 1..].iter().rposition(|x| x > &vec[i]).unwrap() + i + 1;
    vec.swap(i, j);
    vec[i + 1..].reverse();
    return true;
  } else {
    vec.reverse();
    return false;
  }
}
