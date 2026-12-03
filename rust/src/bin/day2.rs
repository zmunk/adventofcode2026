use std::collections::HashMap;
use itertools::Itertools;

fn part1(inp: &str, indices: &HashMap<char, i32>) -> i32 {
    let mut curr: i32 = 0;
    for i in inp.chars().map(|c| indices.get(&c).unwrap()) {
        let steps = (i - (curr + 1).rem_euclid(6)).rem_euclid(6) + 1;
        curr += steps;
    }
    return curr;
}

fn part2(inp: &str, indices: &HashMap<char, i32>, verbose: bool) -> i32 {
    let counts: HashMap<_, _> = inp.chars().counts();
    let mut res: i32 = 0;
    let mut curr_col: char = 'r';
    for next_col in "rvbgyo".chars() {
        if let Some(count) = counts.get(&next_col).map(|&x| x as i32) {
            if verbose {
                println!("next_col: {:?}", next_col);
            }
            let curr_ind = *indices.get(&curr_col).unwrap() as i32;
            let next_ind = *indices.get(&next_col).unwrap() as i32;
            let diff = (curr_ind - next_ind).rem_euclid(6);
            if verbose {
                println!("diff: {:?}", diff);
                println!("count: {:?}", count);
                println!("count * 6 - diff = {:?}", count * 6 - diff);
                println!("");
            }
            res += count * 6 - diff;
            curr_col = next_col;
        }
    }
    return res;
}
fn main() {

    let input = &"gogggvgoygogooooygggvyvrovogrovgyooyyrgggovogvogroryvorrgorrovvogvgogvroygoygvvovvgvroygoyrgvovvgoovyyrrroyvovvogrgvoorgggoovoyvvoogggrvroogyryygyyrogroorgogrgvyrvooyvvoggvgoygroogrovrgygggoygovgvvyrvvvovovorgggooorgvvgrrgyvgyoyogvgoyyovgoyrvvogvyvovoovoogrvggoggoooyoorgorrgrrvyrvyyggorggoogyrgyoovrgrgogorgyoovvrrovooorrovvorrryrvvorryrvgggvogrorrvoroggovvggoovovgoygvgrvgooorvvooooyyoogvroyrgorggrggogyygogggggyrogygrvgrooovoooorvoyrovvgygororvvvvrovroygyogryoogyyogogvygyororrgvgrggorgggvvvogrygrroyvoorovrovvgorgvygrvvovoyvovggyovoygggovrooygggovggogvrgvgrooogooooyoovrrgggggoogvyorvorvgggggyroryogrrgryoyvrgvgorgogoogovyvvyggvgrgroyrvgggogovvvovgrvvgooogggyvrggyrovvggrvvgggrrrvgvgoorvgogvryrvorvrvgoyoogoovgvgyygggyvgvyggoogrvoogovoyryvvvvgvrogovyovorrorgggyvvvvvgyvgvrgyvggvyggrogogrogoyrogoogoyoyovygoggvrgogovoggyyrgogggrggvoorvyooogyorooggrvyyogryggogrovvgvyvgyooovggrgyrrgovvgyroovyovggvyygggrgvrrggvvyggvvoovvvrovyvvgvovogrgvgvogoyrvovvogovgyvroorvgyovoyvgoooorgogrooyg";

    let indices: HashMap<char, i32> = String::from("roygbv")
        .chars()
        .enumerate()
        .map(|(i, b)| (b, i as i32))
        .collect::<HashMap<_, _>>();

    assert_eq!(part1("roygbv", &indices), 11);
    assert_eq!(part1("vbgyor", &indices), 30);
    assert_eq!(part1("vvvvvv", &indices), 35);

    println!("part1: {:?}\n", part1(input, &indices));

    assert_eq!(part2("rybryb", &indices, false), 32);
    assert_eq!(part2("vrvbvg", &indices, false), 33);
    assert_eq!(part2("groovyyoyo", &indices, false), 55);
    assert_eq!(part2("roygbvroygbvroygbv", &indices, false), 103);

    println!("part2: {:?}\n", part2(input, &indices, false));

}

// cargo watch -x 'run --bin day2'
