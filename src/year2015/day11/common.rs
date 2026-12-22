use std::collections::BTreeSet;

pub fn is_valid_password(password: &String) -> bool {
  // One increasing straight of three
  let mut flag = false;
  for window in password.as_bytes().windows(3) {
    if window[0] + 1 == window[1] && window[1] + 1 == window[2] {
      flag = true;
      break;
    }
  }
  if !flag {
    return false;
  }

  // No i, o, or l
  for char in password.as_bytes() {
    match char {
      b'i' | b'o' | b'l' => {
        return false;
      }
      _ => {}
    }
  }

  // Aleast two different non-overlapping pair of letters
  let mut m: BTreeSet<u8> = BTreeSet::new();
  for window in password.as_bytes().windows(2) {
    if window[0] == window[1] {
      m.insert(window[0]);
    }
  }
  if m.len() < 2 {
    return false;
  }

  return true;
}

pub fn get_password(input: &String) -> Result<String, String> {
  let mut password: Option<String> = None;
  for line in input.lines() {
    if !password.is_none() {
      return Err("Password should only be in a single line.".to_string());
    }
    password = Some(line.to_string());
  }
  let password = password.ok_or("Password not found in input file.".to_string())?;
  if password.as_bytes().iter().any(|b| {
    return !(*b >= b'a' && *b <= b'z');
  }) {
    return Err("The password should only consist of lowercase characters.".to_string());
  }
  return Ok(password);
}

pub fn next_password(password: &mut String) {
  if password.is_empty() {
    return;
  }

  unsafe {
    for char in &mut password.as_bytes_mut().iter_mut().rev() {
      if *char == b'z' {
        *char = b'a';
      } else {
        *char += 1;
        break;
      }
    }
  }
}
