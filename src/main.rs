use std::io::Write;
use std::process::exit;
use std::{env::args, fs::File, io::Read};

mod helpers;
mod utils;
use libc::{EXIT_FAILURE, EXIT_SUCCESS};
use utils::get_problems::get_problems;

mod year2015;

fn main() {
  let args: Vec<String> = args().collect();
  if args.len() < 2 {
    println!("Usage: {} <year>/<day>/<part>", args[0]);
    println!("       {} <year>/<day>", args[0]);
    println!("       {} <year>", args[0]);
    println!("Flags:");
    println!("  -c: Check the answer against the answer file");
    println!("  -w: Write the answer to the answer file (IGNORES -c)");
    println!(
      "Note that {} does not contain any actual argument parsing and just simply will apply -c and -w to the problems after the flags have been supplied",
      args[0]
    );
  }
  let mut failure = false;
  let mut check = false;
  let mut write = false;
  let problems = get_problems();
  for arg in args[1..].iter() {
    if arg == "-c" {
      check = true;
      continue;
    }
    if arg == "-w" {
      write = true;
      continue;
    }
    for (name, problem) in problems.range::<String, _>(arg..) {
      if !name.starts_with(arg) {
        break;
      }
      let input_file = File::open(problem.input_file_path.clone());
      if input_file.is_err() {
        eprintln!("Failed to open input file: {}", problem.input_file_path);
        failure = true;
        continue;
      }
      let mut input = String::new();
      let _ = input_file.unwrap().read_to_string(&mut input);
      let received_answer = (problem.solution)(input);
      if received_answer.is_err() {
        eprintln!("{}", received_answer.unwrap_err());
        failure = true;
        continue;
      }
      let received_answer = received_answer.unwrap();
      if write {
        let answer_file = File::options()
          .write(true)
          .create(true)
          .truncate(true)
          .open(problem.answer_file_path.clone());
        if answer_file.is_err() {
          eprintln!("Failed to open answer file: {}", problem.answer_file_path);
          failure = true;
          continue;
        }
        answer_file
          .unwrap()
          .write_all(received_answer.as_bytes())
          .unwrap();
        println!("Successfully written the answer for {}", name);
      } else if check {
        let answer_file = File::open(problem.answer_file_path.clone());
        if answer_file.is_err() {
          eprintln!("Failed to open answer file: {}", problem.answer_file_path);
          failure = true;
          continue;
        }
        let mut answer = String::new();
        let _ = answer_file.unwrap().read_to_string(&mut answer);
        if received_answer != answer {
          eprintln!(
            r#"Solution to {} does not match the answer
Expected answer: {}
Got:             {}"#,
            name, answer, received_answer
          );
          failure = true;
          continue;
        }
        println!("PASS: {}", name);
      } else {
        println!("{}: {}", name, received_answer);
      }
    }
  }
  if failure {
    exit(EXIT_FAILURE);
  } else {
    exit(EXIT_SUCCESS);
  }
}
