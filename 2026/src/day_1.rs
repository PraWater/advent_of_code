use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

pub fn part_a(input: &str) -> i32 {
    let mut freq_map: HashMap<i32, i32> = HashMap::new();

    for line in input.split('\n') {
        if !line.is_empty() {
            let num: i32 = line.parse().unwrap();
            *freq_map.entry(num).or_default() += 1;
        }
    }

    let mut heap: BinaryHeap<(i32, i32)> =
        freq_map.into_iter().map(|(id, freq)| (freq, id)).collect();

    let mut ans: i32 = 1;
    for _ in 0..3 {
        ans *= heap.pop().unwrap().1;
    }
    ans
}

pub fn part_b(input: &str) -> i32 {
    let mut freq_map: HashMap<i32, i32> = HashMap::new();

    for line in input.split('\n') {
        if !line.is_empty() {
            let num: i32 = line.parse().unwrap();
            *freq_map.entry(num).or_default() += 1;
        }
    }

    let mut heap: BinaryHeap<Reverse<(i32, i32)>> = freq_map
        .into_iter()
        .map(|(id, freq)| Reverse((freq, id)))
        .collect();

    let mut ans: i32 = 1;
    for _ in 0..3 {
        ans *= heap.pop().unwrap().0.1;
    }
    ans
}
