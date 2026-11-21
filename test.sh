#!/bin/bash
# Runs every day that has an answers.txt (line 1 = part 1, line 2 = part 2)
# and checks the output still matches. Optionally restrict to one year:
#   ./test.sh 2025

cd "$(dirname "$0")" || exit 1

YEAR_FILTER=${1:-}
pass=0
fail=0
skip=0

for answers in */day*/answers.txt; do
    [ -f "$answers" ] || continue
    dir=$(dirname "$answers")
    year=${dir%%/*}
    day=$((10#${dir##*/day}))

    if [ -n "$YEAR_FILTER" ] && [ "$year" != "$YEAR_FILTER" ]; then
        continue
    fi

    if [ ! -s "$dir/input.txt" ]; then
        echo "SKIP $year day $day (no input.txt)"
        skip=$((skip + 1))
        continue
    fi

    expected1=$(sed -n 1p "$answers")
    expected2=$(sed -n 2p "$answers")

    start=$(date +%s)
    output=$(./aoc "$year" "$day")
    elapsed=$(( $(date +%s) - start ))
    actual1=$(printf '%s\n' "$output" | sed -n 's/^Part 1: \{0,1\}//p')
    actual2=$(printf '%s\n' "$output" | sed -n 's/^Part 2: \{0,1\}//p')

    if [ "$actual1" == "$expected1" ] && [ "$actual2" == "$expected2" ]; then
        echo "PASS $year day $day (${elapsed}s)"
        pass=$((pass + 1))
    else
        echo "FAIL $year day $day"
        [ "$actual1" == "$expected1" ] || echo "  part 1: expected '$expected1', got '$actual1'"
        [ "$actual2" == "$expected2" ] || echo "  part 2: expected '$expected2', got '$actual2'"
        fail=$((fail + 1))
    fi
done

echo
echo "$pass passed, $fail failed, $skip skipped"
[ "$fail" -eq 0 ]
