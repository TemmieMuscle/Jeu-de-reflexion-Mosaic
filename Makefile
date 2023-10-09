CC= gcc
CFLAGS= -Wall -std=c99
LDFLAGS= -L.
LDLIBS= -lgame
AR=ar

all : game_text

game_text: game_text.o libgame.a
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS) 

game_text.o: game_text.c game_aux.h game.h
	$(CC) $(CFLAGS) -c $<

.PHONY : clean
clean :
	rm -f *.o game_text