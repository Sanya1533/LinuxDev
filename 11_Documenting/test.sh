#!/bin/sh

set -eu

guess=${GUESS:-$PWD/guess}
test_dir=$(mktemp -d)
trap 'rm -rf "$test_dir"' EXIT HUP INT TERM
output="$test_dir/output"

answers()
{
    printf 'Yes\nNo\nYes\nYes\nYes\nNo\nNo\n'
}

answers | LC_ALL=C "$guess" > "$output"
grep -q 'Your number is 73!' "$output"

answers | LC_ALL=C "$guess" -r > "$output"
grep -q 'Your number is LXXIII!' "$output"

LC_ALL=C "$guess" --help > "$output"
grep -q 'use Roman numerals' "$output"

LC_ALL=C "$guess" --help-md > "$output"
grep -q '^# Number guessing game' "$output"
