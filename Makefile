CC=gcc 
CFLAGS=-Wall -W -Isrc

chess: src/*.c src/*.h
	$(CC) $(CFLAGS) src/*.c -o build/chess

perft: tests/perft.c
	$(CC) $(CFLAGS) tests/perft.c src/board.c src/movegen.c src/makemove.c -o build/perft
