#include "Alloc.h"
#define TRUE 1
#define FALSE 0

int alloc(Graph graph, int n){
	int cond;
	Stack stack;
	List teste;
	cond = 0;
	stack = simplify(graph, n);
	cond = assign(graph, stack, n);
	if(cond == -1)
		return 0;
	return 1;
}

Vertic potencialSpill(Graph graph, int n);

Stack simplify(Graph gra, int n){
	int i, removed, k, ps;
	Stack stack;
	Vertic vertic, verticPS, verticRemover;
	List vertics;
	Posic it;
	stack = createStack();
	k = getKGraph(gra);
	vertics = getVertics(gra);
	removed = TRUE;
	while(removed){
		verticRemover = NULL;
		removed = FALSE;
		it = getFirst(vertics);
		while(it != NULL){
			vertic = get(vertics,it);
			if(getGrauVertic(gra, vertic) < n && ValidyVertic(gra,vertic) && getIdVertic(gra,vertic) > k){
				if(verticRemover == NULL) verticRemover = vertic;
				else if(getGrauVertic(gra,vertic) < getGrauVertic(gra,verticRemover)) verticRemover = vertic;
				else if (getGrauVertic(gra, vertic) == getGrauVertic(gra, verticRemover)){
					if (getIdVertic(gra,vertic) < getIdVertic(gra,verticRemover)) verticRemover = vertic;
				}
				removed = TRUE;
			}
			it = getNext(vertics,it);
		}
		if(removed){
			printf("Push: %d\n", getIdVertic(gra, verticRemover));
			removeVertic(gra, verticRemover);
			push(stack,verticRemover);
		}
		else if(!removed && ExistVertic(gra)){
			verticPS = potencialSpill(gra, n);
			removeVertic(gra, verticPS);
			push(stack, verticPS);
			printf("Push: %d *\n", getIdVertic(gra, verticPS));
			removed = TRUE;
		}
	}
	return stack;
}

Vertic potencialSpill(Graph gra, int n){
	int i, maior, k;
	Vertic vertic, aux, bla;
	List vList;
	Posic it;
	vertic = NULL;
	maior = 0;
	k = getKGraph(gra);
	vList = getVertics(gra);
	it = getFirst(vList);
	while(it != NULL){
		aux = get(vList,it);
		if(getIdVertic(gra,aux) > k && ValidyVertic(gra,aux) && getGrauVertic(gra,aux) > maior){
			maior = getGrauVertic(gra,aux);
			vertic = aux;
		}
		else if (getIdVertic(gra,aux) > k && ValidyVertic(gra,aux) && getGrauVertic(gra,aux) == maior){
			if(getIdVertic(gra, aux) < getIdVertic(gra, vertic)){
				maior = getGrauVertic(gra,aux);
				vertic = aux;
			}
		}
		it = getNext(vList,it);
	}
	return vertic;
}

int assign(Graph graph, Stack stack, int n){
	Posic it;
	int k, color, x;
	Vertic v;
	k = getKGraph(graph);
	it = pop(stack);
	while(it != NULL){
		v = it;
		addVertic(graph, getIdVertic(graph,v));
		color = VerifyColor(graph, v, n);
		if(color == -1){
			printf("Pop: %d -> NO COLOR AVAILABLE\n", getIdVertic(graph, v));
			return -1;
		}
		else{
			pintVertic(graph, v, color);
			printf("Pop: %d -> %d\n", getIdVertic(graph, v), color);
		}
		it = pop(stack);
	}
	return 1;
}