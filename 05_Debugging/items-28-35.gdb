set pagination off
set confirm off
set $number = 0

break range.c:37
commands 1
    silent
    set $number = $number + 1
    if $number >= 28 && $number <= 35
        printf "@@@ number=%d start=%d stop=%d step=%d current=%d\n", $number, start, stop, step, current
    end
    continue
end

run -100 100 3 > /dev/null
