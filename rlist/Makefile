rbuff_list: main2.o rlist.o
	gcc -Wall -Wextra -o rbuff_list main2.o rlist.o

main2.o: main2.c rlist.h
	gcc -c -Wall -Wextra main2.c -o main2.o

rlist.o: rlist.h rlist.c
	gcc -c -Wall -Wextra rlist.c -o rlist.o

clean:
	rm -f main2.o rlist.o rbuff_list