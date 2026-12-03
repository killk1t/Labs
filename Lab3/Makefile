.PHONY: all clean

all: lab3

lab3: main.o queue.o sorting.o io.o
	gcc main.o queue.o sorting.o io.o -o lab3

main.o: main.c queue.h sorting.h io.h 
	gcc -c main.c -o main.o

queue.o: queue.c queue.h io.h
	gcc -c queue.c -o queue.o

sorting.o: sorting.c queue.h io.h sorting.h
	gcc -c sorting.c -o sorting.o

io.o: io.c io.h queue.h
	gcc -c io.c -o io.o

clean: 
	rm -f lab3 gen *.o

gen: generator.c
	gcc generator.c -o gen