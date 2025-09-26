#ifndef AUXILIARY_H
#define AUXILIARY_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define AUXILIAR_T 97

typedef struct No {
    char *chave;
    void *conteudo;
    struct No *proximo;
} No;

typedef struct Auxilliary {
    No **mesa;
} Auxilliary;

typedef struct AuxNo {
    int data;
    struct AuxNo* next;
} AuxNo;

typedef struct {
    AuxNo* top;
    int tamanho;
} Aux;

Auxilliary* criarAuxiliar();
Aux* criar();
void inserir(Aux* aux, int data);
void remover(Aux* aux, int data);
void update(Auxilliary* aux, char* chave, void* conteudo);
void* busca(Auxilliary *aux, char *chave);
void printar(Aux* aux);
void libertarAuxiliar(Auxilliary *ht);
#endif

typedef struct Linnha {
    char *indetificador;
    int registradorAss;
    int fim, inicio;
} Linha;

Aux* registradorAss(Auxilliary *aux, Linha** linhas, int tamanho, int k);
void registradorCors(Linha **linhas, int tamanho);
void spillAs(Auxilliary *aux, char **registrador, int tamanho, int k, Linha *linhaSpill);
