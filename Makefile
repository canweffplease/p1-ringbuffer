output: rbuff.o main.o
	gcc -g -Wall -Wextra -o output main.o rbuff.o

main.o: main.c rbuff.h
	gcc -c -g -Wall -Wextra main.c -o main.o

rbuff.o: rbuff.c rbuff.h
	gcc -c -g -Wall -Wextra rbuff.c -o rbuff.o

clean:
	rm -f output main.o rbuff.o