#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "Auxiliary.h"

int funcaoAux(char* chave) {
    int aux = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        aux += chave[i];
    }
    return aux % AUXILIAR_T;
}

No* criarNo(char* chave, void* conteudo) {
    No* newNo = (No*)malloc(sizeof(No));
    newNo->chave = strdup(chave);
    newNo->conteudo = conteudo;
    newNo->proximo = NULL;
    return newNo;;
}

Auxilliary* criarAuxiliar() {
    int i;
    Auxilliary* aux = (Auxilliary*)malloc(sizeof(Auxilliary));
    aux->mesa = (No**)malloc(AUXILIAR_T * sizeof(No*));
    for(i = 0; i < AUXILIAR_T; i++){ aux->mesa[i] = NULL;}
    return aux;
}

Aux* criar() {
    Aux* aux = malloc(sizeof(Aux));
    aux->top = NULL;
    aux->tamanho = 0;
    return aux;
}

void inserir(Aux* aux, int data) {
    AuxNo* node = malloc(sizeof(AuxNo));
    node->data = data;
    if (aux->top == NULL) {aux->top = node; node->next = node; } 
    else {
        AuxNo* atual = aux->top;
        while (atual->next != aux->top) {
            atual = atual->next;
        }
        atual->next = node;
        node->next = aux->top;
    }
    aux->tamanho++;
}

void remover(Aux* aux, int data) {
    if (aux->top == NULL) return;
    AuxNo* atual = aux->top;
    AuxNo* prev = NULL;
    do {
        if (atual->data == data) {
            if (prev != NULL) {
                prev->next = atual->next;
                if (atual == aux->top) { aux->top = atual->next;}
                free(atual);
                aux->tamanho--;
                return;
            } else {
                if (atual->next == aux->top) {
                    free(atual);
                    aux->top = NULL;
                    aux->tamanho--;
                    return;
                } else { AuxNo* ultimo = aux->top;
                    while (ultimo->next != aux->top) {ultimo = ultimo->next;}
                    aux->top = atual->next;
                    ultimo->next = aux->top;
                    free(atual);
                    aux->tamanho--;
                    return;
                }
            }
        }
        prev = atual;
        atual = atual->next;
    } while (atual != aux->top);
}

void update(Auxilliary* aux, char* chave, void* conteudo) {
    if (aux == NULL || chave == NULL || conteudo == NULL) {return;}
    int id = funcaoAux(chave);
    No* newNo = criarNo(chave, conteudo);
    if(aux->mesa[id] == NULL){
        aux->mesa[id] = newNo;
    }
    else{
        No* temp = aux->mesa[id];
        while(temp->proximo != NULL){
            if(strcmp(temp->chave, chave) == 0){
                temp->conteudo = conteudo;
                free(newNo->chave);
                free(newNo);
                return;
            }
            temp = temp->proximo;
        }
        if(strcmp(temp->chave, chave) == 0){
            temp->conteudo = conteudo;
            free(newNo->chave);
            free(newNo);
            return;
        }
        temp->proximo = newNo;
    }
}

void* busca(Auxilliary* aux, char* chave) {
    if (aux == NULL || chave == NULL) { return NULL; }
    int id = funcaoAux(chave);
    if(aux->mesa[id] == NULL){ return NULL;}
    else{
        No* temp = aux->mesa[id];
        while(temp != NULL){
            if(strcmp(temp->chave, chave) == 0){
                return temp->conteudo;
            }
            temp = temp->proximo;
        }
    }
    return NULL;
}

void printar(Aux* aux) {
    if (aux->top == NULL) return;

    AuxNo* atual = aux->top;

    do {
        printf("%d", atual->data);
        if (atual->next != aux->top) printf(", ");
        atual = atual->next;
    } while (atual != aux->top);
}

void libertarAuxiliar(Auxilliary* aux) {
    int i;
    if(aux == NULL){return;}
    for(int i = 0; i < AUXILIAR_T; i++){
        No* temp = aux->mesa[i];
        while(temp != NULL){
            No* aux = temp;
            temp = temp->proximo;
            free(aux->chave);
            free(aux);
        }
    }
    free(aux->mesa);
    free(aux);
}


Aux* registradorAss(Auxilliary *aux, Linha** linhas, int tamanho, int k) {
    int i, j;
    int ativo[k];
    char *registrador[k];
    for (i = 0; i < k; i++) {
        ativo[i] = 0;
        registrador[i] = NULL;
    }
    Aux *loopSpill = criar();

    for (i = 0; i < tamanho; i++) {
        for (j = 0; j < k; j++) {
            if(ativo[j] == 1) {
                Linha *v = busca(aux, registrador[j]);
                if(v->fim <= linhas[i]->inicio) { ativo[j] = 0;  registrador[j] = NULL;}
            }
        }
        int registradorDisponivel = -1;
        for (int j = 0; j < k; j++) {
            if (ativo[j] == 0) {registradorDisponivel = j; break;}
        }
        if (registradorDisponivel != -1) {
            registrador[registradorDisponivel] = linhas[i]->indetificador;
            ativo[registradorDisponivel] = 1;
            linhas[i]->registradorAss = registradorDisponivel;
        } else {
            inserir(loopSpill, i);
            spillAs(aux, registrador, tamanho, k, linhas[i]);
        }
    }
    return loopSpill;
}

void registradorCors(Linha **linhas, int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) {
        printf("%s: ", linhas[i]->indetificador);
        if (linhas[i]->registradorAss == -1) {printf("SPILL\n");} 
        else {printf("%i\n", linhas[i]->registradorAss);}
    }
    printf("----------------------------------------\n");
}

void spillAs(Auxilliary *aux, char **registrador, int tamanho, int k, Linha *linhaSpill) {
    int i;
    Linha **linhas = malloc(sizeof(Linha*) * tamanho);
    linhas[0] = linhaSpill;
    for (i = 0; i < k; i++) { linhas[i + 1] = busca(aux, registrador[i]);}
    int numeroAtual = INT_MAX;
    int levelAtual = -1;
    int finalAtual = INT_MIN;
    int idAtual = 0;
    for (i = 0; i < k + 1; i++) {
        Linha *linha = linhas[i];
        int finalGrande = linha->fim > finalAtual; int finalIgual = linha->fim == finalAtual; int internalPequeno = linha->fim - linha->inicio < levelAtual; int internalIgual = linha->fim - linha->inicio == levelAtual; char *numero = linha->indetificador + 2; int numeroGrande = atoi(numero) > numeroAtual;
        if (finalGrande || (finalIgual && internalPequeno) || (finalIgual && internalIgual && numeroGrande)) {
            numeroAtual = atoi(numero); levelAtual = linha->fim - linha->inicio; finalAtual = linha->fim; idAtual = i;}}
    if (idAtual > 0) {
        Linha *spill = linhas[idAtual];
        linhaSpill->registradorAss = spill->registradorAss;
        registrador[idAtual - 1] = linhaSpill->indetificador;
        spill->registradorAss = -1;
    }
}
