use crate::day_2::part_a;
use crate::day_2::part_b;
use std::fs::read_to_string;
mod day_2;

fn main() {
    let path = "input/02/input.txt";
    let input = read_to_string(path).unwrap();
    let ans_a = part_a(&input);
    let ans_b = part_b(&input);
    print!("A: {ans_a}, B: {ans_b}");
}
