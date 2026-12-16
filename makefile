all: minishell.c
	./minishell
minishell.c: fragmenta.o
	gcc fragmenta.o minishell.c -g -o minishell -Wall
fragmenta.o: fragmenta.c
	gcc -c fragmenta.c -g -Wall
clean:
	rm *.o
	rm minishell
