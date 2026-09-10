#include <stdio.h>

int fibo(int n) {
    int n1 = 0, n2 = 1;

    for(int i = 1; i <= n; i++) {
        // trocando os valores entre os termos
        n1 = n1 + n2;
        n2 = n1 - n2;
        n1 = n1 - n2;

        // somando ao anterior (próximo valor)
        n2 += n1;
    }

    return n1;
}

int main() {
    int n;

    do {
        printf("Insira o numero de termos da sequencia: ");
        scanf("%d", &n);
    
        if(n <= 0) {
            printf("Valor invalido. Tente novamente.\n");
        }
    } while(n <= 0);

    for(int i = 1; i <= n; i++) {
        printf("%d ", fibo(i));
    }

    printf("\n");

    return 0;
}