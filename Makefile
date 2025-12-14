makefile : all:
    gcc -c categories.c -I. -g
    gcc -c fdtable.c -I. -g
    gcc -c pubsub.c -I. -g -Wno-error
    gcc -c main.c -I. -g
    gcc -o exe categories.o fdtable.o pubsub.o main.o -lpthread -lm

clean:
    rm -f *.o exe