#include <stdio.h>

void coordenadas() {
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

void tipo_triangulo() {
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

int main() {
    tipo_triangulo();

    return 0;
}