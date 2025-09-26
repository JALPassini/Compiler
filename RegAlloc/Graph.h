#ifndef GRAPHH__H
#define GRAPHH__H
#include "List.h"

typedef void* Graph;
typedef void* Vertic;
typedef int Aresta;

List getVertics(Graph gra);
Graph makeGraph(int colors,int id);
Vertic FindVertic(Graph gra, int a);
int getIdGraph(Graph gra);
int addVertic(Graph gra, int a);
int VerifyVertic(Graph gra, int a);
int VerifyAresta(Graph gra, int a, int b);
int addAresta(Graph gra, int a, int b);
int getGrauVertic(Graph g, Vertic v);
int getSizeGraph(Graph graph);
int getKGraph(Graph graph);
int ExistVertic(Graph gra);
int pintVertic(Graph gra, Vertic v, int color);
int VerifyColor(Graph graph, Vertic v, int n);
int getColorVertic(Graph graph, Vertic v);
int printGraph(Graph gra);
int getIdVertic(Graph gra, Vertic vert);
int ValidyVertic(Graph gra, Vertic vert);
void removeVertic(Graph gra, Vertic a);
void resetGraph(Graph gra);
void destroiGraph(Graph gra);

#endif
