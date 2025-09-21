CC      = gcc
CFLAGS  = -Wall -Wextra -g
DIST    = ./dist

run: all
	./main.exe

main: main.o help.o lexer.o
	$(CC) $(CFLAGS) $(DIST)/main.o $(DIST)/help.o $(DIST)/lexer.o -o main.exe

main.o: main.c help.h lexer.h
	$(CC) $(CFLAGS) -c main.c -o $(DIST)/main.o

help.o: help.c help.h
	$(CC) $(CFLAGS) -c help.c -o $(DIST)/help.o

lexer.o: lexer.c lexer.h help.h
	$(CC) $(CFLAGS) -c lexer.c -o $(DIST)/lexer.o

all: main

clean:
	rm -f $(DIST)/*.o main.exe
