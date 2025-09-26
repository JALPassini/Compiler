FLEX=flex
BISON=bison
CC=gcc
PROGRAMA = regalloc
LEXICO = lexico.l
SINTATICO = sintatico.y
OBJETOS = Alloc.o List.o Stack.o Graph.o lexico.yy.o sintatico.tab.o

regalloc: $(OBJETOS)
	$(CC) -g $(OBJETOS) -o regalloc -std=c99


Alloc.o: Alloc.c Alloc.h
	gcc -o Alloc.o -c Alloc.c -g -std=c99

List.o: List.c List.h
	gcc -o List.o -c List.c -g -std=c99

Stack.o: Stack.c Stack.h
	gcc -o Stack.o -c Stack.c -g -std=c99

Graph.o: Graph.c Graph.h
	gcc -o Graph.o -c Graph.c -g -std=c99


lexico.yy.o: lexico.yy.h lexico.yy.c sintatico.tab.h
	$(CC) -g -c lexico.yy.c

sintatico.tab.o: sintatico.tab.h sintatico.tab.c lexico.yy.h
	$(CC) -g -c sintatico.tab.c

lexico.yy.h lexico.yy.c: lexico.l
	flex lexico.l

sintatico.tab.h sintatico.tab.c: sintatico.y
	$(BISON) -d -o sintatico.tab.c $(SINTATICO)

clean:
	rm -f *.yy.c
	rm -f *.tab.c
	rm -f *.tab.h
	rm -f *.o
	rm -f regalloc
	rm -f *.tab.h
	rm -f *.tab.o
