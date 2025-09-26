#ifndef ALLOC_H
#define ALLOC_H
#include "Graph.h"
#include "Stack.h"

Stack simplify(Graph graph, int n);
int alloc(Graph graph, int n);
int assign(Graph graph, Stack stack, int n);

#endif
