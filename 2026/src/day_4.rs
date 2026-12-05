fn repeatable(line: &str, length: usize) -> bool {
    let mut substr: Vec<char> = line.get(0..length).unwrap().chars().collect();
    for i in (length..line.len()).step_by(length) {
        let end = (i + length).min(line.len());
        let b = line.get(i..end).unwrap();
        for j in 0..substr.len().min(b.len()) {
            match (substr[j], b.chars().nth(j)) {
                (_, Some('?')) => continue,
                ('?', Some(x)) => substr[j] = x,
                (x, Some(y)) if x == y => continue,
                (_, Some(_)) => return false,
                (_, _) => panic!("unexpected to not have chars"),
            }
        }
    }
    true
}

pub fn part_a(input: &str) -> usize {
    let lines: Vec<&str> = input.trim_end().split('\n').collect();

    let mut ans = 0;
    for line in lines {
        for i in 1..=line.len() {
            if repeatable(line, i) {
                ans += i;
                // println!("{line}: {i}");
                break;
            }
        }
    }
    ans
}

pub fn part_b(input: &str) -> usize {
    let line: String = input.trim_end().split('\n').collect();
    part_a(&line)
}
