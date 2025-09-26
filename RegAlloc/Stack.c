#include "Stack.h"

typedef struct _posic{
  PosicP element;
  Stack next;
}posic;

typedef struct _stack{
  PosicP first;
  int size;
}stack;

Stack createStack(){
  stack *p = (stack*) malloc(sizeof(stack));
  p->first = NULL;
  p->size = 0;
}

void push(Stack pil, PosicP elemento){
  stack *p = (stack*) pil;
  posic *po = (posic*)malloc(sizeof(posic));
  po->element = elemento;
  if(p->first==NULL){
    po->next = NULL;
    p->first = po;
  }
  else{
    po->next = p->first;
    p->first = po;
  }
  p->size++;
}

PosicP pop(Stack pil){
  stack *stackHead = (stack*) pil;
  posic *aux;
  PosicP elementNode;
  if(stackHead->size>1){
    aux = stackHead->first;
    elementNode = aux->element;
    stackHead->first = aux->next;
    stackHead->size--;
    free(aux);
    return elementNode;
  }
  else if(stackHead->size==1){
    aux = stackHead->first;
    elementNode = aux->element;
    stackHead->size--;
    free(aux);
    stackHead->first = NULL;
    return elementNode;
  }
  else{
    return NULL;
  }
}

PosicP topStack(Stack pil){
  stack *p = (stack*) pil;
  posic *aux = NULL;
  if(pil!=NULL){
    if(p->size>0){
      aux = p->first;
      return aux->element;
    }
    else
      return NULL;
  }
  return NULL;
}

PosicP nexttopStack(Stack pil){
  stack *p = (stack*) pil;
  posic *aux = NULL;
  if(pil!=NULL){
    if(p->size>1){
      aux = p->first;
      aux = aux->next;
      return aux->element;
    }
    else
      return NULL;
  }
  return NULL;
}

int getSizeStack(Stack pil){
  stack *p = (stack*) pil;
  return p->size;
}
