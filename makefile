all: board.o GUI.o othello.o
	gcc board.o GUI.o othello.o -o othello -lSDL2

othello.o: othello.c GUI.h board.h
	gcc othello.c -c -o othello.o

board.o: board.c board.h
	gcc board.c -c -o board.o

GUI.o: GUI.c GUI.h board.h
	gcc GUI.c -c -o GUI.o -lSDL2