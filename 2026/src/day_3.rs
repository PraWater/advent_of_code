pub fn part_a(input: &str) -> i32 {
    let grid: Vec<Vec<char>> = input
        .trim_end()
        .split('\n')
        .map(|s| s.chars().collect())
        .collect();
    let x = grid.len();
    let y = grid[0].len();

    let mut ans = 0;
    for i in 0..x - 1 {
        for j in 0..y - 1 {
            if grid[i][j] != '#' {
                continue;
            }
            for a in i + 1..x.min(i + y - j) {
                if grid[a][j] != '#' {
                    continue;
                }
                if grid[i][j + a - i] == '#' && grid[a][j + a - i] == '#' {
                    ans += 1;
                }
            }
        }
    }
    ans
}

pub fn part_b(input: &str) -> i32 {
    let grid: Vec<Vec<char>> = input
        .trim_end()
        .split('\n')
        .map(|s| s.chars().collect())
        .collect();
    let x = grid.len();
    let y = grid[0].len();

    let mut ans = part_a(input);
    for i in 0..x - 1 {
        for j in 0..y - 1 {
            if grid[i][j] != '#' {
                continue;
            }
            // Should be possible to constrain a's and b's range to remove the range checks
            for a in i + 1..x {
                for b in j + 1..y {
                    if grid[a][b] != '#' {
                        continue;
                    }

                    let Some(r1) = (i + b).checked_sub(j) else {
                        continue;
                    };
                    let Some(c1) = (j + i).checked_sub(a) else {
                        continue;
                    };
                    if r1 >= x || c1 >= y || grid[r1][c1] != '#' {
                        continue;
                    }

                    let Some(r2) = (a + r1).checked_sub(i) else {
                        continue;
                    };
                    let Some(c2) = (b + c1).checked_sub(j) else {
                        continue;
                    };
                    if r2 >= x || c2 >= y || grid[r2][c2] != '#' {
                        continue;
                    }
                    ans += 1;
                }
            }
        }
    }
    ans
}
