#include <stdio.h>

int tipo_triangulo(float x, float y, float z) {
    if(x + y > z && x + z > y && y + z > x) {
        if(x == y && x == z) {
            return 1;   // caso equilátero
        }
        if(x != y && x != z && y != z) {
            return 3; // caso escaleno
        }

        return 2;   // caso isóceles
    }
    return 0;   // não forma triângulo
}

int main() {
    float x, y, z;
    short validacao;
    // loop com entrada dos valores dos lados e verificação da corretude dos mesmos
    do {
        printf("Insira tres valores: ");
        if(scanf("%f%f%f", &x, &y, &z) != 3 || x <= 0 || y <= 0 || z <= 0) {
            printf("Entrada invalida. Tente novamente.\n");
            // limpa buffer do teclado caso scanf não tenha lido
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    // este bloco chama a função e envia uma saída conforme seu retorno
    switch(tipo_triangulo(x, y, z)) {
        case 0:
            printf("Os lados nao formam um triangulo.\n");
            break;
        case 1:
            printf("Triangulo equilatero.\n");
            break;
        case 2:
            printf("Triangulo isoceles.\n");
            break;
        case 3:
            printf("Triangulo escaleno.\n");
            break;
        default:
            printf("Ocorreu um erro. Tente novamente.\n");
            break;
    }

    return 0;
}