#ifndef LIST_H
#define LIST_H

typedef void* List;
typedef void* Posic;
typedef void* Item;

List createList();
Posic insert(List list, List it);
Posic insertBefore(List l, Posic p, Item it);
Posic insertAfter(List l, Posic p, Item it);
Posic getFirst(List l);
Posic getLast(List l);
Posic getNext(List l, Posic p);
Posic getPrevious(List l, Posic p);
Item get(List l, Posic p);
int length(List list);
void libertList(List l);
void removeList(List list, Posic it);

#endif
