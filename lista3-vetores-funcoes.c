// O presente arquivo contém todas as funções da lista de exercícios, que podem ser testados através da escolha de cada um no menu inicial

#include <stdio.h>

int compara(int n, float a[n], float b[n]) {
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

void fibonacci(int n, long int v[n]) {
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

int soma_primos(int n, int v[n]) {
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

void busca_todos(int n, int v[n], int chave, int indices[n]) {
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

// a função realiza a busca sequencial do fim ao início do vetor (ordem inversa)
int busca_seq_rec(int n, int v[n], int chave) {
    if(n <= 0) {
        return -1;  // retorna '-1' se não encontrar nenhum valor correspondente
    }

    if(v[n - 1] == chave) {
        return n - 1;
    }

    return busca_seq_rec(n - 1, v, chave);
}

// funções auxiliares
void preenche_vetor_float(int n, float vetor[n]) {
    float termo;

    for(int i = 0; i < n; i++) {
        scanf("%f", &termo);
        vetor[i] = termo;
    }

    while(getchar() != '\n'); // limpa possíveis caracteres extras do buffer do teclado

    return;
}

void preenche_vetor_int(int n, int vetor[n]) {
    int termo;

    for(int i = 0; i < n; i++) {
        scanf("%d", &termo);
        vetor[i] = termo;
    }

    while(getchar() != '\n'); // limpa possíveis caracteres extras do buffer do teclado

    return;
}

int define_tamanho_vetor() {    // esta função faz o tratamento da entrada para o tamanho do vetor
    int n;

    do {
        if(scanf("%d", &n) != 1 || n <= 0) {
            printf("Entrada invalida. Tente novamente.\n");
    
            n = 0; // mantém o loop
            while(getchar() != '\n'); // limpa buffer do teclado
        }
    } while(n == 0);

    return n;
}


// Pela função principal, é possível testar cada uma das funções da lista de exercícios 3
int main() {
    short opcao, validacao;

    printf("= LISTA 3 - VETORES E FUNCOES =\n");
    printf("(1) Comparacao de vetores\n");
    printf("(2) Fibonacci\n");
    printf("(3) Soma primos\n");
    printf("(4) Busca em vetor (iterativa)\n");
    printf("(5) Busca em vetor (recursiva)\n");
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

    printf("\n");
    switch(opcao) {
        case 1: {
            printf("-> Comparacao de vetores\n");

            printf("Digite o tamanho dos vetores: ");
            int n = define_tamanho_vetor();
            float a[n], b[n]; // declarando os vetores com o tamanho escolhido

            // preenchendo os vetores
            printf("Insira os elementos do vetor a: ");
            preenche_vetor_float(n, a);
            printf("Insira os elementos do vetor b: ");
            preenche_vetor_float(n, b);

            // etapa de comparação e impressão do resultado
            printf("Booleano: %i\n", compara(n, a, b));
            break;
        }

        case 2: {
            printf("-> Fibonacci\n");

            printf("Digite o numero de termos: ");
            int n = define_tamanho_vetor();
            long int fibo[n];
            fibonacci(n, fibo);

            // printando os n valores preenchidos no vetor
            for(int i = 0; i < n; i++) {
                printf("%ld ", fibo[i]);
            }
            printf("\n");
            
            break;
        }

        case 3: {
            printf("-> Soma primos\n");

            printf("Digite o tamanho do vetor: ");
            int n = define_tamanho_vetor();
            int vetor[n];

            // preenchendo o vetor
            printf("Insira os elementos do vetor: ");
            preenche_vetor_int(n, vetor);

            printf("Somatorio dos primos: %d\n", soma_primos(n, vetor));
            break;
        }

        case 4: {
            printf("-> Busca em vetor (iterativa)\n");

            // criando as variáveis utilizadas
            printf("Digite o tamanho do vetor: ");
            int n = define_tamanho_vetor();
            int vetor[n], indices[n];

            printf("Insira os elementos do vetor: ");
            preenche_vetor_int(n, vetor);

            int chave, validacao;
            printf("Insira a chave: ");
            do {
                if(scanf("%d", &chave) != 1) {
                    printf("Chave invalida. Tente novamente.\n");
                    validacao = 0;
                    while(getchar() != '\n');
                } else {
                    validacao = 1;
                }
            } while(validacao == 0);
    
            busca_todos(n, vetor, chave, indices);
    
            // imprimindo o vetor de índices na tela
            printf("indices = {");
            for(int i = 0; i < n; i++) { 
                printf("%i", indices[i]);
                if(i != n - 1) {
                    printf(",");
                } else {
                    printf("}\n");
                }
            }
    
            break;
        }

        case 5: {
            printf("-> Busca em vetor (resursiva)\n");

            // criando as variáveis utilizadas
            printf("Digite o tamanho do vetor: ");
            int n = define_tamanho_vetor();
            int vetor[n];

            printf("Insira os elementos do vetor: ");
            preenche_vetor_int(n, vetor);

            int chave, validacao;
            printf("Insira a chave: ");
            do {
                if(scanf("%d", &chave) != 1) {
                    printf("Chave invalida. Tente novamente.\n");
                    validacao = 0;
                    while(getchar() != '\n');
                } else {
                    validacao = 1;
                }
            } while(validacao == 0);

            // imprime na tela o maior índice encontrado para a chave
            printf("%d\n", busca_seq_rec(n, vetor, chave));
            break;
        }

        default: 
            printf("Ocorreu um erro...\n");
            break;
        }

    return 0;
}