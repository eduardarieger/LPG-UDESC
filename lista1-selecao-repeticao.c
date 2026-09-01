#include <stdio.h>

void coordenadas_1() {
    double x, y;
    int validacao;

    do {
        printf("==== COORDENADAS DE UM PONTO ====\n");
        printf("Insira os valores de x e y: ");

        // verifica se a entrada ocorreu corretamente (tipo)
        if(scanf("%lf%lf", &x, &y) != 2) { 
            printf("ERRO: Entrada invalida! Tente novamente.\n");
            validacao = 0;

            // limpa o buffer do teclado caso entrada inválida
            while (getchar() != '\n'); 
        } else {
            validacao = 1;
        }
    } while(validacao == 0);


    if(x == 0 && y == 0) {
        printf("-> Origem\n");
        return;
    }
    if(x == 0) {
        printf("-> Eixo Y\n");
        return;
    }
    if(y == 0) {
        printf("-> Eixo X\n");
        return;
    }

    if(x > 0 && y > 0) {
        printf("-> Q1\n");
    } else if(x < 0 && y > 0) {
        printf("-> Q2\n");
    } else if(x < 0 && y < 0) {
        printf("-> Q3\n");
    } else {
        printf("-> Q4\n");
    }

    return;
}

void tipo_triangulo_2() {
    double A, B, C;
    int validacao;

    printf("= TIPO DE TRIANGULO =\n");

    // etapa de entrada de dados:
    do {
        printf("Insira os valores de A, B e C: ");

        // valida entrada correta dos valores
        if(scanf("%lf%lf%lf", &A, &B, &C) != 3 || A == 0 || B == 0 || C == 0) {
            printf("Entrada invalida. Tente novamente\n");
            // limpa o buffer do teclado no caso de entrada invalida (não lida pelo scanf)
            while(getchar() != '\n');
    
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    // etapa de tratamento dos valores:
    // 1. ordenando em ordem decrescente
    while(A < B || B < C) {
        // trocando os valores entre as variáveis
        if (A < B) {
            A = A + B;
            B = A - B;
            A = A - B;
        }
        if(B < C) {
            B = B + C;
            C = B - C;
            B = B - C;
        }
    }

    // 2. verificando condição de existência e tipos
    if(A >= B + C) {
        printf("NAO FORMA TRIANGULO\n");
        return;
    } else {
        if(A*A == B*B + C*C) {
            printf("TRIANGULO RETANGULO\n");
        } else if (A*A > B*B + C*C) {
            printf("TRIANGULO OBTUSANGULO\n");
        } else {
            printf("TRIANGULO ACUTANGULO\n");
        }

        if(A == B && A == C) {
            printf("TRIANGULO EQUILATERO\n");
        } else if (A == B || A == C || B == C) {
            printf("TRIANGULO ISOCELES\n");
        }
    }

    return;
}

void tempo_jogo_3() {
    int inicio, fim, validacao;

    printf("= TEMPO DE JOGO =\n");

    // etapa de entrada de dados:
    do {
        printf("Insira os horarios de inicio e fim de jogo: ");

        // valida entrada correta dos valores
        if(scanf("%d%d", &inicio, &fim) != 2) {
            printf("Entrada invalida. Tente novamente\n");
            // limpa o buffer do teclado no caso de entrada invalida (não lida pelo scanf)
            while(getchar() != '\n');

            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    // cálculo da duração conforme tipo de entrada
    if(inicio == fim) {
        printf("O JOGO DUROU 24 HORA(S)\n");
        return;
    }
    if(inicio > fim) {
        printf("O JOGO DUROU %d HORA(S)\n", 24 - inicio + fim);
        return;
    }

    printf("O JOGO DUROU %d HORA(S)\n", fim - inicio);

    return;
}

void contagem_inteiros_4() {
    int x;
    short n, validacao;
    int pares = 0, impares = 0, positivos = 0, negativos = 0;

    // entrada e checagem de n
    printf("===== PARES, IMPARES, POSITIVOS E NEGATIVOS =====\n");
    do {
        printf("Insira o numero de inteiros que deseja enviar: ");
        if(scanf("%hu", &n) != 1 || n <= 0) {
            printf("Entrada invalida. Tente novamente.\n");

            while(getchar() != '\n');

            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    // entrada dos valores + contagem
    for(int i = 1; i <= n; i++) {
        printf("Insira o %do valor: ", i);
        scanf("%d", &x);
        // etapa de verificação + contagem
        if(x % 2 == 0) {
            pares += 1;
        } else {
            impares += 1;
        }
        if(x > 0) {
            positivos += 1;
        } else if(x != 0) {
            negativos += 1;
        }
    }

    printf("\n%d valor(es) par(es)\n", pares);
    printf("%d valor(es) impar(es)\n", impares);
    printf("%d valor(es) positivo(s)\n", positivos);
    printf("%d valor(es) negativo(s)\n", negativos);

    return;
}

void medias_ponderadas_5() {
    short n, validacao;
    double p2, p3, p5;

    printf("= MEDIAS PONDERADAS =\n");
    // entrada de dados e checagem
    do {
        printf("Digite o numero de casos a calcular: ");
        if(scanf("%hu", &n) != 1 || n <= 0) {
            printf("Entrada invalida. Tente novamente.\n");

            validacao = 0;
            while(getchar() != '\n');    // limpa o buffer do teclado caso o valor digitado != int
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    for(int i = 1; i <= n; i++) {
        // entrada dos tres valores e checagem da corretude da mesma
        do {
            printf("Insira tres valores para compor a media: ");
            if(scanf("%lf%lf%lf", &p2, &p3, &p5) != 3) {
                printf("Entrada invalida. Tente novamente.\n");
    
                while(getchar() != '\n');
                validacao = 0;
            } else {
                validacao = 1;
            }
        } while(validacao == 0);
        // saída da media calculada
        printf("%.1lf\n", (2 * p2 + 3 * p3 + 5 * p5) / 10);
    }

    return;
}

void soma_impares_consecutivosI_6() {
    int X, Y, soma = 0;
    short validacao;
    
    printf("= SOMA DE IMPARES CONSECUTIVOS I =\n");
    // entrada e checagem dos valores de X e Y:
    do {
        printf("Insira os valores de X e Y: ");
        if(scanf("%d%d", &X, &Y) != 2) {
            printf("Entrada invalida. Tente novamente.\n");

            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    // organizando X sempre como MENOR elemento para entrar no loop (algoritmo de troca de valores)
    if(X > Y) {
        X = X + Y;
        Y = X - Y;
        X = X - Y;
    }
    // caso X seja par, torna-se ímpar antes de entrar no loop while
    if(X % 2 == 0) {
        X++;
    } else {    // caso ímpar, inicia pelo primeiro ímpar após o valor de entrada
        X += 2;
    }
    // soma de ímpar em ímpar
    while(X < Y) {
        soma += X;
        X += 2;
    }
    // saída do resultado
    printf("%d\n", soma);

    return;
}

void soma_impares_consecutivosII_7() {
    int X, Y;
    short n, validacao;

    printf("= SOMA DE IMPARES CONSECUTIVOS II =\n");
    // entrada de n e checagem de sua corretude
    do {
        printf("Digite o numero de casos de teste: ");
        if(scanf("%d", &n) != 1 || n < 1) {
            printf("Entrada invalida. Tente novamente.\n");
            
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);
    // executa n vezes entrada e validação de X e Y + organização das variáveis + cálculo da soma + print da soma
    for(int i = 1; i <= n; i++) {
        int soma = 0; // reinicia a variável a cada loop
        // entrada e validação de X e Y
        do {
            printf("Insira os valores de X e Y: ");
            if(scanf("%d%d", &X, &Y) != 2) {
                printf("Entrada invalida. Tente novamente.\n");

                while(getchar() != '\n');
                validacao = 0;
            } else { 
                validacao = 1;
            }
        } while(validacao == 0);
        // organiza as variáveis (X sempre como o menor valor)
        if(X > Y) {
            X = X + Y;
            Y = X - Y;
            X = X - Y;
        }
        // prepara o X para entrar no somatório
        if(X % 2 == 0) {
            X++;
        } else {
            X += 2;
        }

        while(X < Y) {
            soma += X;
            X += 2;
        }
        
        printf("%d\n", soma);
    }
    
    return;
}

int main() {
    soma_impares_consecutivosII_7();

    return 0;
}