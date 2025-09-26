#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Graph.h"
#include "Stack.h"

typedef struct _vertic{
  List arestas;
  int id;
  int grau;
  int valid;
  int color;
}vertic;

typedef struct _graph{
  int k;
  int id;
  List vertics;
}graph;

List getVertics(Graph gra){
  graph *g = (graph*) gra;

  return g->vertics;
}

Graph makeGraph(int colors, int id){
  int i;
  graph *g = (graph*) malloc(sizeof(graph));
  vertic *v = NULL;
  g->vertics = createList();
  for(i = 0; i < colors; i++){
    v = (vertic*) malloc(sizeof(vertic));
    v->arestas = createList();
    v->id = i;
    v->grau = 0;
    v->color = -1;
    v->valid = 1;
    insert(g->vertics,v);
  }
  g->k = colors;
  g->id = id;
  return g;
}

int getIdGraph(Graph gra){
  graph *g = (graph*) gra;

  return g->id;
}

int addVertic(Graph gra, int a){
  graph *g = (graph*) gra;
  vertic *v = NULL;
  v = (vertic*) FindVertic(gra, a);
  if(v != NULL){
    v->valid = 1;
    return 0;
  }
  v = (vertic*) malloc(sizeof(vertic));
  v->arestas = createList();
  v->id = a;
  v->grau = 0;
  v->valid = 1;
  v->color = -1;
  insert(g->vertics,v);
}

Vertic FindVertic(Graph gra, int a){
  graph *g = (graph*) gra;
  Posic it;
  vertic *v;
  it = getFirst(g->vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics,it);
    if(v->id == a){
      return v;
    }
    it = getNext(g->vertics, it);
  }
  return NULL;
}

int VerifyVertic(Graph gra, int a){
  graph *g = (graph*) gra;
  vertic *v;
  Posic it;
  it = getFirst(g->vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics,it);
    if(v->id == a)
      return 1;
    it = getNext(g->vertics, it);
  }
  return 0;
}

int VerifyAresta(Graph gra, int a, int b){
  graph *g = (graph*) gra;
  vertic *v = NULL, *v2;
  int *aresta = NULL;
  Posic it, it2;
  it = getFirst(g->vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics, it);
    if(v->id == a){
      it2 = getFirst(v->arestas);
      while(it2 != NULL){
        aresta = (int*) get(v->arestas, it2);
        v2 = (vertic*) aresta;
        if(v2->id == b)
          return 1;
        it2 = getNext(v->arestas,it2);
        }
        return 0;
    }
    it = getNext(g->vertics, it);
  }
  return 0;
}

int addAresta(Graph gra, int a, int b){
	int *A, *B;
	List arestas, vertics;
  vertic *v, *vA = NULL, *vB = NULL;
	Posic it;
  graph *g;
  g = (graph*) gra;
  if(VerifyAresta(gra,a,b) || a == b){
    return 0;
  }
  A = (int*) malloc(sizeof(int));
  B = (int*) malloc(sizeof(int));
  *A = a;
  *B = b;
  it = getFirst(g->vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics, it);
    if(v->id == a || v->id == b){
      if(v->id == a) vA = v;
      else vB = v;
    }
    it = getNext(g->vertics, it);
  }
  if(vA == NULL || vB == NULL)
    return 0;
  insert(vA->arestas,vB);
  insert(vB->arestas,vA);
  vA->grau = vA->grau + 1;
  vB->grau = vB->grau + 1;
    return 1;
}

void removeVertic(Graph gra, Vertic a){
  graph *g = NULL;
  vertic *v = NULL, *v2;
  int cond;
  Posic it;
  g = (graph*) gra;
  v = (vertic*) a;
  it = getFirst(v->arestas);
  while(it != NULL){
    v2 = (vertic*) get(v->arestas, it);
    v2->grau = v2->grau - 1;
    it = getNext(v->arestas,it);
  }
  v->valid = 0;
}

int getGrauVertic(Graph gra, Vertic x){
  vertic *v = (vertic*) x;
  return v->grau;
}

int printGraph(Graph gra){
  graph *g = (graph*) gra;
  List vertics = NULL;
  List arestas = NULL;
  vertic *v = NULL;
  vertic *v2 = NULL;
  Posic it = NULL;
  Posic it2 = NULL;
  printf("\n\n>>>>>>> COMECANDO IMPRESSAO DE GRAph <<<<<<<<<<\n");
  vertics = g->vertics;
  it = getFirst(vertics);
  while(it != NULL){
    v = (vertic*) get(vertics,it);
    printf("Vertic %d valid? %d:", v->id, v->valid);
    arestas = v->arestas;
    it2 = getFirst(arestas);
    while(it2 != NULL){
      v2 = (vertic*) get(arestas,it2);
      printf(" ->%d", v2->id);
      it2 = getNext(arestas,it2);
    }
    printf("   grau: %d\n", v->grau);
    it = getNext(vertics,it);
  }
}

void destroiGraph(Graph gra){
  graph *g = (graph*) gra;
  vertic *v;
  List vertics, arestas;
  Posic it;
  vertics = g->vertics;
  it = getFirst(vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics, it);
    libertList(v->arestas);
    free(v);
    it = getNext(g->vertics, it);
  }
  free(g->vertics);
  free(g);
}

int getSizeGraph(Graph gra){
	graph *g = (graph*) gra;
  vertic *v = NULL;
  Posic it;
  int cont;
  cont = 0;
  it = getFirst(g->vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics, it);
    if(v->valid)
      cont++;
    it = getNext(g->vertics, it);
  }
  return cont;
}

int getKGraph(Graph gra){
	graph *g = (graph*) gra;
	return g->k;
}

int ValidyVertic(Graph gra, Vertic vert){
	vertic *v = (vertic*) vert;
	return v->valid;
}

int ExistVertic(Graph gra){
	graph *g = (graph*) gra;
  vertic *v = NULL;
  Posic it;

  it = getFirst(g->vertics);
  while(it != NULL){
    v = (vertic*) get(g->vertics, it);
    if(v->valid && v->id >= g->k)
      return 1;
    it = getNext(g->vertics, it);
  }
	return 0;
}

int getColorVertic(Graph graph, Vertic v){
  vertic *vert = (vertic*) v;
  return vert->color;
}

int VerifyColor(Graph gra, Vertic vert, int n){
	int *disp, i, k;
  graph *g = (graph*) gra;
  vertic *v = (vertic*) vert, *vAux = NULL;
  Posic it;
  k = g->k;
  disp = (int*) malloc(sizeof(int)* n);
  for(i = 0; i < n; i++)
    disp[i] = 1;
  it = getFirst(v->arestas);
  while(it != NULL){
    vAux = (vertic*) get(v->arestas,it);
    if(vAux->id < n){
      disp[vAux->id] = 0;
    }
    else{
      if(vAux->valid && vAux->color != -1){
        disp[vAux->color] = 0;
      }
    }
    it = getNext(v->arestas, it);
  }
  for(i = 0; i < n; i++){
    if(disp[i])
      return i;
  }
	return -1;
}

int pintVertic(Graph gra, Vertic vert, int color){
	graph *g = (graph*) gra;
  vertic *v = (vertic*) vert;
  if(!v->valid || color >= g->k)
    return -1;
  v->color = color;
	return 1;
}

int getIdVertic(Graph gra, Vertic vert){
  vertic *v = (vertic*) vert;
  return v->id;
}

void resetGraph(Graph gra){
  List l;
  Posic it;
  vertic *v;
  graph *g = (graph*) gra;
  l = g->vertics;
  it = getFirst(l);
  while(it != NULL){
    v = (vertic*) get(l, it);
    v->valid = 1;
    v->grau = length(v->arestas);
    it = getNext(l, it);
  }
}