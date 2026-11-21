# Advent of Code

## Setup

Create a new day:
```bash
./newday.sh <year> <day>
```

This creates:
- `<year>/day<##>/solution.cpp` - solution template
- `<year>/day<##>/problem.md` - copy problem description here
- `<year>/day<##>/example.txt` - paste the puzzle's example input here
- `<year>/day<##>/input.txt` - puzzle input (downloaded automatically if a session cookie is set)

To auto-download inputs, put your adventofcode.com `session` cookie in
`~/.config/aoc/session` or the `AOC_SESSION` environment variable.

Puzzle inputs, examples, and problem text are gitignored, per the
[AoC request](https://adventofcode.com/about#faq_copying) not to publish them.

## Compile and Run

```bash
make
./aoc <year> <day>            # runs on input.txt
./aoc <year> <day> example    # runs on example.txt (any <name>.txt in the day dir works)
```

## Tests

Once a day is solved, put the accepted answers in `<year>/day<##>/answers.txt`
(line 1 = part 1, line 2 = part 2). Then:

```bash
make test             # check every day still produces its answers
make test YEAR=2025   # just one year
```
