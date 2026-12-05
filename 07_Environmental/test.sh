#!/bin/sh

set -eu

rhasher=${RHASHER:-$PWD/rhasher}
test_dir=$(mktemp -d)
trap 'rm -rf "$test_dir"' EXIT HUP INT TERM

sample="$test_dir/sample"
actual="$test_dir/actual"
expected="$test_dir/expected"
errors="$test_dir/errors"

printf 'file contents\n' > "$sample"

file_md5=$(md5sum "$sample" | cut -d ' ' -f 1 | tr 'a-f' 'A-F')
file_sha1=$(sha1sum "$sample" | cut -d ' ' -f 1 | tr 'a-f' 'A-F')
text_md5=$(printf 'hello' | md5sum | cut -d ' ' -f 1 | tr 'a-f' 'A-F')
text_sha1=$(printf 'hello' | sha1sum | cut -d ' ' -f 1 | tr 'a-f' 'A-F')

{
    printf 'MD5 %s\n' "$sample"
    printf 'SHA1 %s\n' "$sample"
    printf 'MD5 "hello ignored words\n'
    printf 'SHA1 "hello\n'
    printf 'md5 "hello\n'
    printf 'TTH "hello\n'
    printf 'tth "hello\n'
} | "$rhasher" > "$actual"

{
    printf '%s\n' "$file_md5"
    printf '%s\n' "$file_sha1"
    printf '%s\n' "$text_md5"
    printf '%s\n' "$text_sha1"
    printf '%s\n' 'XUFAKrxLKna5cZ2REBfFkg=='
} > "$expected"

head -n 5 "$actual" | cmp - "$expected"
sed -n '6p' "$actual" | grep -Eq '^[0-9A-F]{48}$'
sed -n '7p' "$actual" | grep -Eq '^[A-Za-z0-9+/]{32}$'

{
    printf 'UNKNOWN "hello\n'
    printf 'MD5 %s/missing\n' "$test_dir"
    printf 'SHA1\n'
    printf 'MD5 "hello\n'
} | "$rhasher" > "$actual" 2> "$errors"

printf '%s\n' "$text_md5" | cmp - "$actual"
grep -q 'Unknown hash algorithm' "$errors"
grep -q 'Cannot hash' "$errors"
grep -q 'Missing argument' "$errors"
