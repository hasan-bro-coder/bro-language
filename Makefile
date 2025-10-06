CC      = gcc
CFLAGS  = -Wall -Wextra -g -lm
DIST    = ./dist

run: all
	./main.exe

test:
	$(CC) main.c library/*.c language/*.c native/*.c -g -o main.exe
	valgrind -s --tool=memcheck ./main.exe

main:
	$(CC) main.c library/*.c language/*.c native/*.c  $(CFLAGS) -o main.exe

# main: main.o help.o lexer.o parser.o
# 	$(CC) $(CFLAGS) $(DIST)/main.o $(DIST)/help.o $(DIST)/lexer.o $(DIST)/parser.o -o main.exe

# main.o: main.c help.h lexer.h parser.h
# 	$(CC) $(CFLAGS) -c main.c -o $(DIST)/main.o

# help.o: help.c help.h
# 	$(CC) $(CFLAGS) -c help.c -o $(DIST)/help.o

# lexer.o: lexer.c lexer.h help.h
# 	$(CC) $(CFLAGS) -c lexer.c -o $(DIST)/lexer.o

# parser.o: parser.c parser.h lexer.c lexer.h help.h
# 	$(CC) $(CFLAGS) -c parser.c -o $(DIST)/parser.o

all: main

website:
	emcc main.c library/*.c -o ./web/src/backend/main.js -s EXPORTED_FUNCTIONS='["_main","_run","_Lexer","_malloc","_free"]' -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","stringToUTF8"]' -s NO_EXIT_RUNTIME=1  -s ALLOW_MEMORY_GROWTH=1

clean:
	rm -f $(DIST)/*.o main.exe
