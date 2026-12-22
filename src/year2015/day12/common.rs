use std::{collections::BTreeMap, iter::Peekable, ptr::null, str::Bytes};

pub type JSONArray = Vec<JSON>;
pub type JSONObject = BTreeMap<String, JSON>;
pub type JSONNumber = i64;
pub type JSONString = String;

#[derive(Debug)]
pub enum JSON {
  Array(JSONArray),
  Object(JSONObject),
  Number(JSONNumber),
  String(JSONString),
  Undefined,
}

#[inline(always)]
fn parse_array(mut array: &mut JSONArray, mut bytes: &mut Peekable<Bytes>) -> Result<(), String> {
  // Eat the '['
  bytes.next();

  // Empty Array
  match bytes.peek() {
    Some(b']') => {
      bytes.next();
      return Ok(());
    }
    Some(_) => {}
    None => {
      return Err("Unexpected end of file when parsing JSON object.".to_string());
    }
  }

  loop {
    // Parse an element
    let mut element = JSON::Undefined;
    parse_json(&mut element, &mut bytes)?;

    // Now add it to the array
    array.push(element);

    match bytes.peek() {
      Some(b',') => {
        bytes.next();
      }
      Some(b']') => {
        // Eat the trailing ']'
        bytes.next();
        return Ok(());
      }
      Some(_) => {
        return Err("Unexpected character found when parsing JSON array.".to_string());
      }
      None => {
        return Err("Unexpected end of file when parsing JSON array.".to_string());
      }
    }
  }
}

#[inline(always)]
fn parse_object(object: &mut JSONObject, mut bytes: &mut Peekable<Bytes>) -> Result<(), String> {
  // Eat the '{'
  bytes.next();

  // Empty Object
  match bytes.peek() {
    Some(b'}') => {
      bytes.next();
      return Ok(());
    }
    Some(_) => {}
    None => {
      return Err("Unexpected end of file when parsing JSON object.".to_string());
    }
  }

  loop {
    // Get key
    let mut key = JSONString::new();
    parse_string(&mut key, &mut bytes)?;

    // Get the ':'
    if !bytes.peek().is_some() || !bytes.next().is_some_and(|b| b == b':') {
      return Err("Expected colon after string when parsing JSON object".to_string());
    }

    // Now get the value
    let mut value = JSON::Undefined;
    parse_json(&mut value, &mut bytes)?;

    // Now add the key-value pair
    object.insert(key, value);

    match bytes.peek() {
      Some(b',') => {
        bytes.next();
      }
      Some(b'}') => {
        // Eat the trailing '}'
        bytes.next();
        return Ok(());
      }
      Some(_) => {
        return Err("Unexpected character found when parsing JSON object.".to_string());
      }
      None => {
        return Err("Unexpected end of file when parsing JSON object.".to_string());
      }
    }
  }
}

#[inline(always)]
fn parse_number(
  mut number: &mut JSONNumber,
  mut bytes: &mut Peekable<Bytes>,
) -> Result<(), String> {
  *number = 0;
  // First parse the '-'ve sign out
  let neg = (*bytes.peek().unwrap() == b'-');
  if neg {
    bytes.next();
  }

  // Now ensure that the next character is a digit
  match bytes.peek() {
    Some(b'0'..=b'9') => {}
    Some(_) => {
      return Err("Unable to parse number in JSON.".to_string());
    }
    None => {
      return Err("Unexpected end of file when parsing number in JSON.".to_string());
    }
  }

  loop {
    match bytes.peek() {
      Some(b'0'..=b'9') => {
        *number *= 10;
        *number += ((bytes.next().unwrap() - b'0') as i64);
      }
      Some(_) | None => {
        if neg {
          *number *= -1;
        }
        return Ok(());
      }
    }
  }
}

#[inline(always)]
fn parse_string(
  mut string: &mut JSONString,
  mut bytes: &mut Peekable<Bytes>,
) -> Result<(), String> {
  // Eat the '"'
  bytes.next();

  loop {
    match bytes.peek() {
      Some(b'"') => {
        bytes.next();
        return Ok(());
      }
      Some(c) => {
        string.push(*c as char);
        bytes.next();
      }
      None => {
        return Err("Unexpected end of file when parsing string in JSON.".to_string());
      }
    }
  }
}

#[inline(always)]
fn parse_json(json: &mut JSON, mut bytes: &mut Peekable<Bytes>) -> Result<(), String> {
  match bytes.peek() {
    Some(b'[') => {
      let mut array = JSONArray::new();
      parse_array(&mut array, &mut bytes)?;
      *json = JSON::Array(array);
    }
    Some(b'{') => {
      let mut object = JSONObject::new();
      parse_object(&mut object, &mut bytes)?;
      *json = JSON::Object(object);
    }
    Some(b'"') => {
      let mut string = JSONString::new();
      parse_string(&mut string, &mut bytes)?;
      *json = JSON::String(string);
    }
    Some(b'-') | Some(b'0'..=b'9') => {
      let mut number: JSONNumber = 0;
      parse_number(&mut number, &mut bytes)?;
      *json = JSON::Number(number);
    }
    Some(b'\n') | Some(b'\r') => {
      bytes.next();
      parse_json(json, bytes)?;
    }
    Some(_) => {
      return Err("Failed to parse JSON".to_string());
    }
    None => {
      return Err("Unexpected end of JSON string when parsing".to_string());
    }
  }
  return Ok(());
}

pub fn parse(input: &String) -> Result<JSON, String> {
  let mut json = JSON::Undefined;
  let mut bytes = input.bytes().into_iter().peekable();

  parse_json(&mut json, &mut bytes)?;

  return Ok(json);
}
