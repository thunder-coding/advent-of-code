use crate::year2015::day12::common::*;

#[inline(always)]
pub fn sum_array(array: &JSONArray) -> Result<i64, String> {
  let mut curr = 0;
  for element in array {
    curr += sum(element)?;
  }
  return Ok(curr);
}

#[inline(always)]
pub fn sum_object(object: &JSONObject) -> Result<i64, String> {
  let mut curr = 0;
  for (_, value) in object.iter() {
    if let JSON::String(value) = value
      && value == "red"
    {
      return Ok(0);
    }
    curr += sum(value)?;
  }
  return Ok(curr);
}

#[inline(always)]
pub fn sum(json: &JSON) -> Result<i64, String> {
  match json {
    JSON::Undefined => {
      return Err(
        "Undefined isn't supposed to be there in parsed JSON. JSON parser is buggy?".to_string(),
      );
    }
    JSON::Number(num) => {
      return Ok(*num);
    }
    JSON::String(_) => {}
    JSON::Array(array) => {
      return Ok(sum_array(array)?);
    }
    JSON::Object(object) => {
      return Ok(sum_object(object)?);
    }
  }
  return Ok(0);
}

pub fn part2(input: String) -> Result<String, String> {
  let json = parse(&input)?;
  return Ok(sum(&json)?.to_string());
}
