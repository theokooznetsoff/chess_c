CC=gcc 
CFLAGS=-Wall -W -Isrc -O2 

chess: src/*.c src/*.h
	$(CC) $(CFLAGS) src/*.c -o build/chess -lmenu -lncurses

perft: tests/perft.c
	$(CC) $(CFLAGS) tests/perft.c src/board.c src/movegen.c src/makemove.c -o build/perft

engine: tests/engineSpeed.c
	$(CC) $(CFLAGS) tests/engineSpeed.c src/board.c src/movegen.c src/makemove.c src/engine.c src/hash.c -o build/engine


