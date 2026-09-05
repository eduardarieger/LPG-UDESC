#include <stdio.h>

int compara(float a[], float b[], int n) {
    while(n > 0) {
        n--;    // prepara n como 'capacidade - 1' para uso nos vetores e redução a cada repetição (análise da esquerda pra direita)

        if(a[n] == b[n]) {
            continue;   // caso os termos sejam iguais, apenas continua para a próxima repetição
        } else {
            return 0; // ao encontrar o primeiro termo diferente, termina a função retornando 0
        }
    }
    return 1;   // caso todos os termos analisados sejam iguais, o laço termina e retorna 1
}

/*
Pela função principal, é possível testar cada uma das funções da lista.
Em cada caso da estrutura 'switch-case', pode-se alterar os dados para testar o funcionamento das funções. 
*/
int main() {
    short opcao, validacao;

    printf("= LISTA 3 - VETORES E FUNCOES =\n");
    printf("(1) Comparacao de vetores\n");
    printf("(2)\n");
    printf("(3)\n");
    printf("(4)\n");
    printf("(5)\n");
    do {
        printf("\nDigite o numero do exercicio: ");
        if(scanf("%hu", &opcao) != 1 || opcao < 1 || opcao > 5) {
            printf("Entrada invalida. Tente novamente.");
    
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    switch(opcao) {
        case 1:
            // altere os valores dentro dos vetores para testar a função
            float a[5] = {1.2, 4.5, 0.3, 99, 100.45};
            float b[5] = {1.2, 4.5, 0.3, 99, 100.45};

            printf("Booleano: %i\n", compara(a, b, 5));
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        default: 
            printf("Ocorreu um erro...\n");
            break;
    }

    return 0;
}