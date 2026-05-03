CC = gcc
FLAGS = -Wall -Wextra -g -Isrc/file_handler -Isrc/lexical_analysis -Isrc
SOURCES = main.c src/file_handler/file_handler.c src/lexical_analysis/token.c src/lexical_analysis/lexer.c
LIBS = 

build:
	$(CC) -o main $(SOURCES) $(FLAGS) 

clean:
	rm ./main