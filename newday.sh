#!/bin/bash
# Scaffolds <year>/day<##>/ and downloads the puzzle input if a session cookie is available.
#
# Session cookie (from adventofcode.com's "session" cookie in your browser), first found wins:
#   - $AOC_SESSION environment variable
#   - ~/.config/aoc/session file
# AoC asks automated tools to identify themselves; set AOC_USER_AGENT to e.g.
# "github.com/<you>/aoc by <your-email>" to include your contact info.

if [ "$#" -ne 2 ]; then
    echo "Usage: ./newday.sh <year> <day>"
    exit 1
fi

if ! [[ $1 =~ ^[0-9]+$ && $2 =~ ^[0-9]+$ ]]; then
    echo "Error: year and day must be numbers"
    exit 1
fi

cd "$(dirname "$0")" || exit 1

YEAR=$1
DAY=$((10#$2))  # Convert to integer to strip leading zeros
DAY_PADDED=$(printf "%02d" "$DAY")  # Pad to 2 digits

# Validate year (AoC started in 2015)
CURRENT_YEAR=$(date +%Y)
if [ "$YEAR" -lt 2015 ] || [ "$YEAR" -gt "$CURRENT_YEAR" ]; then
    echo "Error: Year must be between 2015 and ${CURRENT_YEAR}"
    exit 1
fi

# Validate day (1-25)
if [ "$DAY" -lt 1 ] || [ "$DAY" -gt 25 ]; then
    echo "Error: Day must be between 1 and 25"
    exit 1
fi

DAY_DIR="${YEAR}/day${DAY_PADDED}"
mkdir -p "$DAY_DIR"

# Create solution.cpp from template
SOLUTION_FILE="${DAY_DIR}/solution.cpp"
if [ ! -f "$SOLUTION_FILE" ]; then
    sed -e "s/{{YEAR}}/${YEAR}/g" -e "s/{{DAY}}/${DAY}/g" \
        templates/solution.cpp.template > "$SOLUTION_FILE"
fi

# Create problem.md from template
PROBLEM_FILE="${DAY_DIR}/problem.md"
if [ ! -f "$PROBLEM_FILE" ]; then
    sed -e "s/{{YEAR}}/${YEAR}/g" -e "s/{{DAY}}/${DAY}/g" \
        templates/problem.md.template > "$PROBLEM_FILE"
fi

# Create empty example.txt for the puzzle's sample input
EXAMPLE_FILE="${DAY_DIR}/example.txt"
[ -f "$EXAMPLE_FILE" ] || touch "$EXAMPLE_FILE"

# Download input.txt (or create it empty if no session cookie is set)
INPUT_FILE="${DAY_DIR}/input.txt"
if [ ! -s "$INPUT_FILE" ]; then
    SESSION=${AOC_SESSION:-}
    if [ -z "$SESSION" ] && [ -f "$HOME/.config/aoc/session" ]; then
        SESSION=$(tr -d '[:space:]' < "$HOME/.config/aoc/session")
    fi

    if [ -n "$SESSION" ]; then
        # Cookie goes in via stdin so it never shows up in `ps`
        if printf 'Cookie: session=%s\n' "$SESSION" | curl -fsS -H @- \
                -A "${AOC_USER_AGENT:-aoc-newday.sh}" \
                -o "$INPUT_FILE" \
                "https://adventofcode.com/${YEAR}/day/${DAY}/input"; then
            echo "Downloaded input to ${INPUT_FILE}"
        else
            echo "Warning: could not download input (puzzle not unlocked yet, or session expired?)"
            rm -f "$INPUT_FILE"
            touch "$INPUT_FILE"
        fi
    else
        touch "$INPUT_FILE"
        echo "No AOC_SESSION set; paste your input into ${INPUT_FILE}"
    fi
fi

echo "Created ${DAY_DIR}"
