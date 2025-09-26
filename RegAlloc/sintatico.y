%output "sintatico.tab.c"
%defines "sintatico.tab.h"

%{
#define YYMAXDEPTH 1000000000000000000
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexico.yy.h"
#include "Alloc.h"
#include "Graph.h"
#include "List.h"
void adiVertics(Graph graph,int vertex,List list);
void startAlloc(Graph graph);
extern char* yytext;
int yyerror(char *s);
extern int yylex();
int print_teste(int test);
int vertex;
int registers;
int id;
int n;
int lgc=0;
Graph graph;
List list;

%}

%union{
  int int_t;
}

%token END_LINE
%token END_FILE
%token <int_t> NUM
%token COLON
%token ASSIGN
%token GRAPH
%token K
%token EDGE
%token MOVE


%start start

%type <int_t> K
%type <int_t> registers
%type <int_t> GRAPH
%type <int_t> program

%%

  start: END_FILE {exit(0);}
        | program start {}
  ;

  program: graph registers program2 { startAlloc(graph); destroiGraph(graph);}
  ;

  program2: declares program2 {  }
           |  {}
  ;

  graph: GRAPH NUM COLON END_LINE{id = $2; }
  ;

  registers: K ASSIGN NUM END_LINE{registers = $3; graph = makeGraph(registers,id);}
  ;

  declares: NUM EDGE declares2 {vertex = $1; addVertic(graph,vertex); adiVertics(graph,vertex,list); libertList(list); }
             | NUM MOVE move {}
  ;

  declares2: NUM declares2  {int *n = (int *)malloc(sizeof(int)); *n=$1; insert(list,n);}
              | NUM END_LINE {int *n = (int *)malloc(sizeof(int));*n=$1;list=createList(); insert(list,n); }
              | NUM END_FILE {int *n = (int *)malloc(sizeof(int));*n=$1;list=createList(); insert(list,n); }
  ;

  move: NUM move2{}
  ;

  move2:  NUM MOVE NUM move2 {}
       |  END_LINE {}

%%

void startAlloc(Graph graph){
  int *graphStatus;

  graphStatus = (int*) malloc(sizeof(int) * getKGraph(graph));
  if(lgc==1) printf("\n");
  printf("Graph %d -> Physical Registers: %d\n", getIdGraph(graph), getKGraph(graph));
  printf("----------------------------------------\n");
  printf("----------------------------------------\n");
  for(int n = getKGraph(graph) ; n > 1 ; n--){
    printf("K = %d\n\n", n);
    if(alloc(graph, n)) graphStatus[n] = 1;
    printf("----------------------------------------\n");
    resetGraph(graph);
  }
  printf("----------------------------------------");
  if(getKGraph(graph) > 0) printf("\n");
  for(int n = getKGraph(graph) ; n > 1 ; n--){
    if( n > 9 )
      printf("Graph %d -> K = %d", getIdGraph(graph), n);
    else
      printf("Graph %d -> K =  %d", getIdGraph(graph), n);
    if(graphStatus[n])
      printf(": Successful Allocation");
    else 
      printf(": SPILL");
    if(n != 2){
      printf("\n");
    }
  }
  lgc=1; 
}

void adiVertics(Graph graph,int vertex,List list){
  Posic item;
  item = getLast(list);
  int *n;
  while (item != NULL) {
    n = (int *)get(list,item);
    addVertic(graph,*n);
    addAresta(graph,vertex,*n);
    item = getPrevious(list,item);
  }
}

int yyerror(char *s){
  printf("Teve algum erro %s",s);
}

int main(int argc, char **argv){
  yyparse();
  return 0;
}
