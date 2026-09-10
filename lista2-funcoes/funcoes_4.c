#include <stdio.h>

int soma_impares(int x, int y) {
    int soma = 0;

    // caso x > y, troca os valores entre as variáveis (organizando termos para a etapa da soma)
    if(x > y) {
        x = x + y;
        y = x - y;
        x = x - y;
    }
    // prepara os valores para o loop de acordo com paridade 
    if(x % 2 == 0) {
        x++;
    } else {
        x += 2;
    }

    while(x < y) {
        soma += x;
        x += 2;
    }

    return soma;
}

int main() {
    int x, y;

    printf("Insira os valores de x e de y: ");
    scanf("%d%d", &x, &y);

    printf("Soma: %i\n", soma_impares(x, y));

    return 0;
}