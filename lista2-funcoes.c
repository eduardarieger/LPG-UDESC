#include <stdio.h>

// EXERCÍCIO 9
float serie_iterativa(int n) {
    float soma = 0;

    for(int i = 1; i <= n; i++) {
        soma += 1.0 / i;
    }

    return soma;
}

float serie_recursiva(int n) {
    if(n == 1) {
        return 1;
    }

    return 1.0 / n + serie_recursiva(n - 1);
}

// EXERCÍCIO 10
float somatorio_e_iterativo(int n) {
    float soma = 0;
    int fat = 1;

    for(int i = 0; i <= n; i++) {
        if(i != 0) {
            fat *= i;
        }
        soma += 1.0 / fat;
    }

    return soma;
}

float somatorio_e_recursivo(int n) {
    if(n == 0) {
        return 1;
    }

    int fat = 1;
    for(int i = 2; i <= n; i++) {
        fat *= i;
    }

    return 1.0 / fat + somatorio_e_recursivo(n - 1);
} 



// funções auxiliares escritas no final do arquivo
int valida_entrada_intervalo(int min, int max);
int valida_entrada_min(int min);
void pausa();
void limpa_terminal();

int main() {
    short opcao;

    do {
        limpa_terminal();   // "limpa" a visão do terminal em execução
        printf("====== MENU DE EXERCICIOS - LISTA 2 ======\n");
        printf("(1) COORDENADAS DE UM PONTO\n");
        printf("(2) TIPOS DE TRIANGULOS\n");
        printf("(3) TEMPO DE JOGO\n");
        printf("(4) PARES, IMPARES, POSITIVOS E NEGATIVOS\n");
        printf("(5) MEDIAS PONDERADAS\n");
        printf("(6) SOMA DE IMPARES CONSECUTIVOS I\n");
        printf("(7) SOMA DE IMPARES CONSECUTIVOS II\n");
        printf("(8) SOMA DE IMPARES CONSECUTIVOS II\n");
        printf("(9) SERIE HARMONICA\n");
        printf("(10) SOMATORIO DE e\n");

        printf("\n*Digite zero (0) para encerrar.\n\n");
        // entrada e validação da opção escolhida (repete caso incorreta):
        do {
            printf("Selecione o numero do exercicio: ");
            if(scanf("%hd", &opcao) != 1 || opcao < 0 || opcao > 10) {
                printf("Entrada invalida. Tente novamente.\n");
                
                while(getchar() != '\n');
                opcao = -1;
            }
        } while (opcao < 0 || opcao > 10);

        limpa_terminal();
        // executa uma das funções baseado na escolha do usuário:
        switch(opcao) {
            case 1:
                
                pausa();
                break;
            case 2:
                
                pausa();
                break;
            case 3: 
                
                pausa();
                break;
            case 4:
                
                pausa();
                break;
            case 5:
                
                pausa();
                break;
            case 6:
                
                pausa();
                break;
            case 7:
                
                pausa();
                break;
            case 8:
                
                pausa();
                break;

            case 9: {
                int n;
                float serie;

                printf("= SERIE HARMONICA =\n");
                n = valida_entrada_min(1);

                int versao;
                printf("Escolha uma versão de calculo:\n");
                printf("(1) Iterativa\n");
                printf("(2) Recursiva\n");
                versao = valida_entrada_intervalo(1, 2);

                if(versao == 1) {
                    serie = serie_iterativa(n);
                } else {
                    serie = serie_recursiva(n);
                }

                printf("Resultado: %f\n", serie);

                pausa();
                break;
            }
                
            case 10: {
                int n, versao;
                float euler;

                printf("= SERIE HARMONICA =\n");
                n = valida_entrada_min(0);

                printf("Escolha uma versão de calculo:\n");
                printf("(1) Iterativa\n");
                printf("(2) Recursiva\n");
                versao = valida_entrada_intervalo(1, 2);

                if(versao == 1) {
                    euler = somatorio_e_iterativo(n);
                } else {
                    euler = somatorio_e_recursivo(n);
                }

                printf("Euler: %f\n", euler);

                pausa();
                break;
            }

            default:
                printf("Encerrando...\n");
                break;
        }
    } while (opcao != 0);  

    return 0;
}

// esta função impede entradas incorretas pelo usuário (exige valor minimo)
int valida_entrada_min(int min) {
    short validacao;
    int n;

    do {
        printf("Digite o valor desejado: ");
        if(scanf("%d", &n) != 1 || n < min) {
            printf("Entrada invalida. Tente novamente.\n");
            
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    return n;
}

// esta função impede entradas incorretas pelo usuário (exige que valor pertença a um intervalo)
int valida_entrada_intervalo(int min, int max) {
    short validacao;
    int n;

    do {
        printf("Digite o valor desejado: ");
        if(scanf("%d", &n) != 1 || n < min || n > max) {
            printf("Entrada invalida. Tente novamente.\n");
            
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    return n;
}

// esta pequena função "pausa" o programa para que o usuário observe o resultado antes de retornar ao menu
void pausa() {
    printf("\nAperte 'Enter' para retornar ao menu\n");
    getchar();  // limpa o buffer do teclado
    while(getchar() != '\n');   // aguarda o usuário pressionar 'enter'

    return;
}
// esta função "limpa" a visão do terminal, movendo o cursos pra cima
void limpa_terminal() {
    // \033[H move o cursor para o canto
    // \033[J limpa a tela a partir da posição do cursor
    printf("\033[H\033[J");
}