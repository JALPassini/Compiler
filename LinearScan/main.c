#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Auxiliary.h"

int main() {
    int cont1, cont2;
    char linha[10000];
    int aju1, aju2, aju3, aju4;
    fscanf(stdin, "K=%i\n", &aju2);

    Linha **linhas = malloc(sizeof(Linha*) * 2000);
    int tamanholinhas = 0;
    while(fgets(linha, 10000, stdin) != NULL) {
        sscanf(linha, "vr%i --> %i %i", &aju1, &aju3, &aju4);
        linhas[tamanholinhas] = malloc(sizeof(linha));
        linhas[tamanholinhas]->indetificador = malloc(sizeof(char) * 10);
        sprintf(linhas[tamanholinhas]->indetificador, "vr%i", aju1);
        linhas[tamanholinhas]->inicio = aju3;
        linhas[tamanholinhas]->fim = aju4;
        linhas[tamanholinhas]->registradorAss = -1;
        tamanholinhas++;
    }
    Auxilliary *aux = criarAuxiliar();
    for (cont1 = 0; cont1 < tamanholinhas; cont1++) {update(aux, linhas[cont1]->indetificador, linhas[cont1]);}
    Aux *saida[tamanholinhas];
    for (cont1 = aju2; cont1 > 1; cont1--) {
        printf("K = %i\n\n", cont1);
        for (cont2 = 0; cont2 < tamanholinhas; cont2++) { Linha *linha = linhas[cont2]; linha->registradorAss = -1;}
        saida[cont1 - 1] = registradorAss(aux, linhas, tamanholinhas, cont1);
        registradorCors(linhas, tamanholinhas);
    }
    printf("----------------------------------------");
    int alinhar = 1;
    if (aju2 > 999) alinhar = 4;
    if (aju2 > 99) alinhar = 3;
    if (aju2 > 9) alinhar = 2;
    for(cont1 = aju2; cont1 >= 2; cont1--) {
        printf("\nK = %*.i: ", alinhar, cont1);
        Aux* resultado = saida[cont1 - 1];
        if (resultado->tamanho == 0) printf("Successful Allocation");
        else {
            printf("SPILL on interation(s): ");
            printar(resultado);
        }
    }
    return 0;
}