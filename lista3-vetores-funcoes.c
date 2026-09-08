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

void fibonacci(long int v[], int n) {
    long int n1 = 0, n2 = 1;

    if(n > 0) {
        for(int i = 0; i < n; i++) {
            v[i] = n1;

            // troca de valores entre n1 e n2
            n1 = n1 + n2;
            n2 = n1 - n2;
            n1 = n1 - n2;
            // adiciona o valor antigo de n2 (agora em n1), ao valor novo de n2 (valor antigo de n1). Ou seja, n2 = n1 + n2
            n2 += n1;
        }
    }
    return;
}

int soma_primos(int v[], int n) {
    int somatorio = 0, primo;

    for(int i = 0; i < n; i++) {
        primo = 1;
        // este bloco verifica se é primo
        if(v[i] <= 1) { 
            primo = 0;
        } else {
            for(int j = 2; j * j <= v[i]; j++) {
                if(v[i] % j == 0) {
                    primo = 0;
                    break; // ao detectar o primeiro divisor, interrompe o loop
                }
            }
        }
        // caso, após os testes, seja primo, inclui no somatório
        if(primo == 1) {
            somatorio += v[i];
        }
    }
    return somatorio;
}

void busca_todos(int v[], int n, int chave, int indices[]) {
    unsigned short idx = 0; // indíce de controle do vetor indices
    for(int i = 0; i < n; i++) {
        if(v[i] == chave) { // se o elemento de v corresponder à chave, seu índice é armazenado
            indices[idx] = i;
            idx++; 
        }
    }
    // se o numero de índices armazenados != capacidade total do vetor, preenche os espaços restantes com '-1'
    if(n != idx) {
        while(n != idx) {
            indices[idx] = -1;
            idx++;
        }
    }
    return;
}

/*
Pela função principal, é possível testar cada uma das funções da lista.
Em cada caso da estrutura 'switch-case', pode-se alterar os dados para testar o funcionamento das funções. 
*/
int main() {
    short opcao, validacao;

    printf("= LISTA 3 - VETORES E FUNCOES =\n");
    printf("(1) Comparacao de vetores\n");
    printf("(2) Fibonacci\n");
    printf("(3) Soma primos\n");
    printf("(4) Busca em vetor\n");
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
            // altere os valores para testar a função
            long int fibo[94] = {0}; // vetor nulo com capacidade máxima de 94 termos
            int n2 = 30;  // número de termos a preencher no vetor
            
            fibonacci(fibo, n2);

            // printando os n valores preenchidos no vetor
            for(int i = 0; i < n2; i++) {
                printf("%ld ", fibo[i]);
            }
            printf("\n");
            
            break;
        case 3:
            // altere os valores para testar a função
            int vetor_soma_primos[5] = {-1, 0, 13, 1, 43};

            printf("Somatorio dos primos: %i\n", soma_primos(vetor_soma_primos, 5));
            break;
        case 4:
            // altere os valores para testar a função
            int v[10] = {3, 6, 7, -1, 3, 12, 9, 8, 3, 17};
            int indices[10] = {0};
            int n4 = 10, chave = 3;

            busca_todos(v, n4, chave, indices);

            // imprimindo o vetor de índices na tela
            printf("indices = {");
            for(int i = 0; i < n4; i++) { 
                printf("%i", indices[i]);
                if(i != n4 - 1) {
                    printf(",");
                } else {
                    printf("}\n");
                }
            }

            break;
        case 5:
            break;
        default: 
            printf("Ocorreu um erro...\n");
            break;
    }

    return 0;
}