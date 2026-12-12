CC = cc
LEX = flex
YACC = bison
CFLAGS = -std=gnu17 -g
YFLAGS = -d

.PHONY: all clean
all: sim
sim: gram.tab.o lex.yy.o idhash.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
gram.tab.o lex.yy.o: asm.h gram.tab.h
idhash.o: asm.h
gram.tab.c gram.tab.h &: gram.y
	$(YACC) $(YFLAGS) -o gram.tab.c $<
lex.yy.c: asm.l
	$(LEX) -o $@ $<
clean:
	rm -f sim *.o lex.yy.c gram.tab.c gram.tab.h
