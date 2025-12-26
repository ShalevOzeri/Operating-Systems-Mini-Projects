prog1: list.o main.o
    gcc -o prog1 list.o main.o -o prog1

list.o: list.c list.h
    gcc -g -c list.c

	
main.o: main.c list.h
	
	gcc -g -c main.c


clean:
	rm -f *.o prog1













