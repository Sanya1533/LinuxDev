CFLAGS = -Wall -Wextra -fPIC
PROGRAMS = prog prog-a prog-so

.PHONY: all test clean

all: liboutput_static.a liboutput.so $(PROGRAMS)

prog: prog.o fun.o const.o
	cc $^ -o $@

liboutput_static.a: fun.o const.o
	ar rcs $@ $^

prog-a: prog.o liboutput_static.a
	cc $^ -o $@

liboutput.so: fun.o const.o
	cc -shared $^ -o $@

prog-so: prog.o liboutput.so
	cc prog.o -L. -loutput -o $@

prog.o fun.o: outlib.h

test: all
	./prog > prog-noargs.out 2>&1
	./prog one > prog-one.out 2>&1
	./prog one two three > prog-three.out 2>&1
	./prog-a > prog-a-noargs.out 2>&1
	./prog-a one > prog-a-one.out 2>&1
	./prog-a one two three > prog-a-three.out 2>&1
	LD_LIBRARY_PATH=. ./prog-so > prog-so-noargs.out 2>&1
	LD_LIBRARY_PATH=. ./prog-so one > prog-so-one.out 2>&1
	LD_LIBRARY_PATH=. ./prog-so one two three > prog-so-three.out 2>&1
	cmp prog-noargs.out prog-a-noargs.out
	cmp prog-noargs.out prog-so-noargs.out
	cmp prog-one.out prog-a-one.out
	cmp prog-one.out prog-so-one.out
	cmp prog-three.out prog-a-three.out
	cmp prog-three.out prog-so-three.out

clean:
	rm -f *.o *.a *.so $(PROGRAMS) *.out
