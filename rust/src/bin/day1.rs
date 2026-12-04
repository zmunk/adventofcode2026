use std::fs;
use itertools::Itertools;

fn sorted_by_count(inp: &str) -> Vec<i32> {
    inp
        .lines()
        .map(str::parse::<i32>)
        .map(|x| x.unwrap())
        .collect::<Vec<_>>()
        .into_iter()
        .counts()
        .into_iter()
        .sorted_by_key(|x| x.1)
        .rev()
        .map(|(x, _)| x)
        .collect()
}

fn main() {

    let sample = "\
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76";

    println!("Sample top 3: {:?}", sorted_by_count(sample)
        .into_iter()
        .take(3)
        .fold(1, |acc, x| acc * x)
    );

    println!("Sample bottom 3: {:?}", sorted_by_count(sample)
        .into_iter()
        .rev()
        .take(3)
        .fold(1, |acc, x| acc * x)
    );

    println!("Top 3: {:?}",
        sorted_by_count(&fs::read_to_string("../inputs/day1.txt").unwrap())
        .into_iter()
        .take(3)
        .fold(1, |acc, x| acc * x)
    );

    println!("Sample bottom 3: {:?}",
        sorted_by_count(&fs::read_to_string("../inputs/day1.txt").unwrap())
            .into_iter()
            .rev()
            .take(3)
            .fold(1, |acc, x| acc * x)
    );
}

// cargo watch -x 'run --bin day1'
