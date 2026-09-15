#include <stdio.h>

int soma_iterativa(int n) {
    int soma = 0;

    while(n > 0) {
        soma += n;
        n--;
    }

    return soma;
}

int soma_recursiva(int n) {
    if(n == 1) {
        return 1;
    }

    return n + soma_recursiva(n-1);
}

int main () {
    int n, opcao;

    do {
        printf("Selecione FORMA DE CÁLCULO:\n");
        printf("(1) Função iterativa\n");
        printf("(2) Função recursiva\n");
        printf("Digite aqui: ");
        if(scanf("%d", &opcao) != 1 || opcao < 1 || opcao > 2) {
            printf("Entrada invalida. Tente novamente.\n");
    
            while(getchar() != '\n');
            opcao = 0;
        }
    } while(opcao == 0);

    do {
        printf("Digite o valor de n: ");
        if(scanf("%d", &n) != 1 || n < 1) {
            printf("Entrada invalida. Tente novamente.\n");
    
            while(getchar() != '\n');
            n = 0;
        }
    } while(n == 0);

    switch(opcao) {
        case 1:
            printf("%d\n", soma_iterativa(n));
            break;
        case 2:
            printf("%d\n", soma_recursiva(n));
            break;
        default:
            printf("Encerrando...");
            break;
    }

    return 0;
}