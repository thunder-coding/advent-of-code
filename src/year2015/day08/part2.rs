fn is_hex(b: u8) -> bool {
  return (b >= b'0' && b <= b'9') || (b >= b'a' && b <= b'f');
}

fn encode_escape(string: &mut std::str::Bytes) -> Result<u32, String> {
  match string.next() {
    Some(b'x') => {
      let a = string.next();
      let b = string.next();
      if a.is_none() || b.is_none() || !is_hex(a.unwrap()) || !is_hex(b.unwrap()) {
        return Err("Hexadecimal escape sequence not properly terminated.".to_string());
      }
      return Ok(1);
    }
    Some(b'\\') | Some(b'\"') => {
      return Ok(2);
    }
    Some(_) => {
      return Ok(1);
    }
    None => {
      return Err("Unterminated escape sequence.".to_string());
    }
  }
}

fn encode_string(string: &mut std::str::Bytes) -> Result<u32, String> {
  let mut ans: u32 = 4;
  if string.next() != Some(b'"') {
    return Err("Expected line to begin with string '\"'".to_string());
  }
  loop {
    match string.next() {
      Some(b'\\') => {
        ans += encode_escape(string)?;
      }
      Some(b'\"') => {
        if string.len() != 0 {
          return Err("Line not ending with string literal end.".to_string());
        }
        return Ok(ans);
      }
      Some(_) => {}
      None => {
        return Err("Unterminated string literal.".to_string());
      }
    }
  }
}

pub fn part2(input: String) -> Result<String, String> {
  let mut ans: u32 = 0;
  for line in input.lines() {
    ans += encode_string(&mut line.bytes())?;
  }
  return Ok(ans.to_string());
}
