set pagination off
set confirm off

break range.c:37
condition 1 current % 5 == 0
commands 1
    silent
    printf "@@@ start=%d stop=%d step=%d current=%d\n", start, stop, step, current
    continue
end

run 1 12 > /dev/null
