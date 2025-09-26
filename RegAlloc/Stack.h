#ifndef STACK__H
#define STACK__H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void *PosicP;
typedef void *Stack;

Stack createStack();
PosicP topStack(Stack pil);
PosicP nexttopStack(Stack pil);
PosicP pop(Stack pil);
void push(Stack pil, PosicP elemento);
int getSizeStack(Stack pil);

#endif
