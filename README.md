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

Puzzle inputs and examples are gitignored; problem text is committed.

## Compile and Run

```bash
make
./aoc <year> <day>            # runs on input.txt
./aoc <year> <day> example    # runs on example.txt (any <name>.txt in the day dir works)
```

Wrong answer and suspect an out-of-bounds read? Rebuild with sanitizers,
which stop at the exact bad line:
```bash
make clean && make EXTRA="-g -fsanitize=address,undefined"
make clean && make            # back to the normal build
```
