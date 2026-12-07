#!/bin/sh

set -eu

guess=${GUESS:-$PWD/guess}
test_dir=$(mktemp -d)
trap 'rm -rf "$test_dir"' EXIT HUP INT TERM

output="$test_dir/output"
errors="$test_dir/errors"

{
    printf 'Yes\n'
    printf 'No\n'
    printf 'Yes\n'
    printf 'Yes\n'
    printf 'Yes\n'
    printf 'No\n'
    printf 'No\n'
} | LC_ALL=C "$guess" > "$output" 2> "$errors"

grep -q 'Your number is 73!' "$output"
test ! -s "$errors"

{
    printf 'Maybe\n'
    printf 'No\n'
    printf 'No\n'
    printf 'No\n'
    printf 'No\n'
    printf 'No\n'
    printf 'No\n'
    printf 'No\n'
} | LC_ALL=C "$guess" > "$output" 2> "$errors"

grep -q 'Your number is 1!' "$output"
grep -q 'Please answer Yes or No.' "$errors"

if LC_ALL=C "$guess" </dev/null > "$output" 2> "$errors"; then
    echo "guess accepted end of input" >&2
    exit 1
fi
grep -q 'Input error.' "$errors"
