#!/bin/sh

set -e

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT

src="$dir/source"
dst="$dir/output"

check()
{
    expected=$1
    shift

    set +e
    "$@" >/dev/null 2>&1
    result=$?
    set -e

    [ "$result" -eq "$expected" ]
}

prepare()
{
    rm -f "$src" "$dst"
    echo "source data" > "$src"
}

failed()
{
    [ -f "$src" ] && [ ! -e "$dst" ]
}

inject()
{
    expected=$1
    syscall=$2
    when=${3:-1}
    prepare
    check "$expected" strace -qq -o /dev/null \
        -e "trace=$syscall" -e "inject=$syscall:error=EIO:when=$when" \
        ./move "$src" "$dst"
    failed
}

check 1 ./move

prepare
check 6 ./move "$src" "$src"
[ -f "$src" ]

prepare
check 2 strace -qq -o /dev/null -P "$src" -e trace=openat \
    -e inject=openat:error=EACCES:when=1 ./move "$src" "$dst"
failed

prepare
check 3 strace -qq -o /dev/null -P "$dst" -e trace=openat \
    -e inject=openat:error=EACCES:when=1 ./move "$src" "$dst"
failed

inject 4 fstat 3
inject 5 fstat 4

inject 7 ftruncate

prepare
check 8 strace -qq -o /dev/null -e trace=read \
    -e inject=read:error=EIO:when=2 ./move "$src" "$dst"
[ -f "$src" ] && [ ! -e "$dst" ]

inject 9 write
inject 10 fsync
inject 11 close 3
inject 12 close 4
inject 13 unlink

prepare
check 14 strace -qq -o /dev/null \
    -e trace=fsync,unlink -e inject=fsync:error=EIO:when=1 \
    -e inject=unlink:error=EACCES:when=1 ./move "$src" "$dst"
[ -f "$src" ] && [ -f "$dst" ]

protected="$dir/PROTECT-source"
echo "protected data" > "$protected"
check 13 env LD_PRELOAD="$PWD/libprotect.so" \
    ./move "$protected" "$dst"
[ -f "$protected" ] && [ ! -e "$dst" ]

prepare
echo "old data" > "$dst"
./move "$src" "$dst"
[ ! -e "$src" ]
echo "source data" | cmp - "$dst"

echo "All tests passed"
