const fn get_index(letter: char) -> i32 {
    match letter {
        'r' => 0,
        'o' => 1,
        'y' => 2,
        'g' => 3,
        'b' => 4,
        'v' => 5,
        _ => panic!("Can't get index for letter not in roygbv"),
    }
}

pub fn part_a(input: &str) -> i32 {
    let mut curr = 0;
    let mut ans = 0;
    for letter in input.trim_end().chars() {
        let new = get_index(letter);
        if curr >= new {
            ans += 6
        }
        ans += new - curr;
        curr = new;
    }
    ans
}

pub fn part_b(input: &str) -> i32 {
    let mut freq_map = [0; 6];

    for letter in input.trim_end().chars() {
        freq_map[get_index(letter) as usize] += 1;
    }

    let mut ans = 0;
    let mut prev = 0;
    ans += 6 * freq_map[0];
    for index in (1..=5_i32).rev() {
        let cnt = freq_map[index as usize];
        if cnt == 0 {
            continue;
        }

        if index <= prev {
            ans += 6
        }
        ans += index - prev;
        ans += 6 * (cnt - 1);
        prev = index;
    }
    ans
}
