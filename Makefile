CC=gcc 
CFLAGS=-Wall -W

chess: src/*.c src/*.h
	$(CC) $(CFLAGS) src/*.c -o chess

perft: tests/perft.c
	$(CC) $(CFLAGS) tests/perft.c src/board.c src/movegen.c src/makemove.c src/eval.c -o perft
