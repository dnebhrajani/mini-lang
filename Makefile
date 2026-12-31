.SUFFIXES:

OBJECTS = minilang.tab.o lex.minilang.o minilang.o libll.o stmt.o expr.o symtab.o
HEADERS = minilang.h libll.h stmt.h expr.h symtab.h 

CC = gcc -ggdb
LEX = flex
YACC = /opt/homebrew/Cellar/bison/3.8.2/bin/bison -d -v -p minilang

minilang : $(OBJECTS) Makefile
	$(CC) -o minilang $(OBJECTS)

lex.minilang.o : lex.minilang.c minilang.tab.h $(HEADERS)
	$(CC) -c lex.minilang.c

minilang.tab.o : minilang.tab.c lex.minilang.c
	$(CC) -c minilang.tab.c

minilang.tab.c minilang.tab.h : minilang.y $(HEADERS)
	$(YACC) minilang.y

lex.minilang.c : minilang.lex $(HEADERS)
	$(LEX) -Pminilang minilang.lex

minilang.o : minilang.c $(HEADERS)
	$(CC) -c minilang.c

libll.o : libll.c $(HEADERS)
	$(CC) -c libll.c

stmt.o : stmt.c $(HEADERS)
	$(CC) -c stmt.c

expr.o : expr.c $(HEADERS)
	$(CC) -c expr.c

symtab.o : symtab.c $(HEADERS)
	$(CC) -c symtab.c

clean : 
	\rm -f *.tab.c *.tab.h lex.*.c *.o *.output *~ minilang
