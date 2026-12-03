#include <stdio.h>

#define PI 3.1415

// EXERCÍCIO 1:
void inc_dec(int *a, int *b) {
    (*a)++;
    (*b)--;
}

// EXERCÍCIO 2:
void troca_valor(float *x, float *y) {
    printf("Valores atuais: x = %.2f, y = %.2f\n", *x, *y);
    float temp = *x;
    *x = *y;
    *y = temp;
    printf("Valores trocados: x = %.2f, y = %.2f\n", *x, *y);
}

// EXERCÍCIO 3:
void calcula_circulo(float raio, float *pPerimetro, float *pArea) {
    *pPerimetro = 2 * PI * raio;
    *pArea = PI * raio * raio;
}

// EXERCÍCIO 4:
void calcula_hora(int totalMinutos, int *ph, int *pm) {
    *ph = totalMinutos / 60;
    *pm = totalMinutos % 60;
}

// EXERCÍCIO 5:
void max_min(int vet[], int tam, int *pMin, int *pMax) {
    *pMin = vet[0];
    *pMax = vet[0];
    for(int i = 1; i < tam; i++) {
        if(*pMin > vet[i]) {
            *pMin = vet[i];
        }
        if(*pMax < vet[i]) {
            *pMax = vet[i];
        }
    }
}

// EXERCÍCIO 6:
void max_vetor(float vet[], int tam, float *pMax, int *pIndice) {
    *pMax = vet[0];
    *pIndice = 0;
    for(int i = 1; i < tam; i++) {
        if(*pMax < vet[i]) {
            *pMax = vet[i];
            *pIndice = i;
        }
    }
}

// EXERCÍCIO 7:
void min_matriz(float mat[3][4], float *pMin, int *pI, int *pJ) {
    *pMin = mat[0][0];
    *pI = 0;
    *pJ = 0;
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 4; j++) {
            if(*pMin > mat[i][j]) {
                *pMin = mat[i][j];
                *pI = i;
                *pJ = j;
            }
        }
    }
}

// Auxiliares:
void menu();
int escolhe_opcao(int *opcao);

void main() {
    int opcao = 1;
    while(opcao > 0) {
        menu();
        while(escolhe_opcao(&opcao) == 0);
        printf("\n");
        switch(opcao) {
            case 0:
                printf("Saindo...\n");
                opcao = 0;
                break;
            case 1: 
            {
                int a, b;
                printf("Escolha valores para a e b: ");
                scanf("%d%d", &a, &b);
                inc_dec(&a, &b);
                printf("Valores finais: a = %d, b = %d\n", a, b);
            }
                break;
            case 2:
            {
                float x, y;
                printf("Escolha valores para x e y: ");
                scanf("%f%f", &x, &y);
                troca_valor(&x, &y);
            }
                break;
            case 3:
            {
                float raio, pPerimetro, pArea;
                printf("Escolha um valor para o raio: ");
                scanf("%f", &raio);
                calcula_circulo(raio, &pPerimetro, &pArea);
                printf("Perimetro: %.2f u.m.\n", pPerimetro);
                printf("Area: %.2f u.m.\n", pArea);
            }
                break;
            case 4:
            {
                int totalMinutos, hora, minutos;
                printf("Insira o total de minutos passados desde 00:00 > ");
                scanf("%d", &totalMinutos);
                calcula_hora(totalMinutos, &hora, &minutos);
                printf("Hora corrente > %02d:%02d\n", hora, minutos);
            }
                break;
            case 5:
            {
                int vet[8] = {1, 4, 8, 23, 9, 0, 12, 10};
                int pMin, pMax;
                max_min(vet, 8, &pMin, &pMax);
                printf("Valor minimo: %d\n", pMin);
                printf("Valor maximo: %d\n", pMax);
                printf("*altere o vetor diretamente no código\n");
            }
                break;
            case 6:
            {
                float vet[8] = {4.24, 64.26, 2.15, 92.06, 79.05, 39.78, 36.08, 80.40};
                float pMax;
                int pIndice;
                max_vetor(vet, 8, &pMax, &pIndice);
                printf("Valor maximo: %.2f\n", pMax);
                printf("Indice: %d\n", pIndice);
            }
                break;
            case 7:
            {
                float mat[3][4] =
                {
                    {1.2, 3.6, 2.1, 0.99},
                    {3.34, 7.68, 9.3, 10.1},
                    {5.55, 8.97, 0.96, 1.26}
                };
                float pMin;
                int pI, pJ;
                min_matriz(mat, &pMin, &pI, &pJ);
                printf("Valor minimo: %.2f\n", pMin);
                printf("Indice ij: [%d][%d]\n", pI, pJ);
            }
                break;
            default:
                printf("Algo deu errado...\n");
        }
    }
}

void menu() {
    printf("\n----- Lista de Ponteiros -----\n");
    printf("(1) Incrementa/decrementa\n");
    printf("(2) Troca valores\n");
    printf("(3) Calculos de circulo\n");
    printf("(4) Calcula hora\n");
    printf("(5) Maximo e minimo\n");
    printf("(6) Maximo vetor\n");
    printf("(7) Minimo matriz\n");
    printf("(0) Sair\n");
    printf("- Escolha um exercicio ");
}

int escolhe_opcao(int *opcao) {
    printf("> ");
    if(scanf("%d", opcao) != 1) {
        printf("Erro: entrada invalida. Tente novamente.\n");
        return 0;
    }
    return 1;
}