#include <stdio.h>

int eh_primo(int p) {
    if(p <= 1) {
        return 0;
    }

    for(int i = 2; i * i <= p; i++) {
        if(p % i == 0) {
            return 0;
        }
    }

    return 1;
}

void lista_primos(int n, int k) {
    if(k < 0) {
        k = 0;
    }

    while(n > 0) {
        k++;

        if(eh_primo(k) == 1) {  // verifica se o valor é primo
            printf("%d ", k);
            n--;    // reduz n apenas quando um primo é encontrado
        }
    }
}

int main() {
    int n, k;

    do {
        printf("Insira os valores de n e de k: ");
        scanf("%d%d", &n, &k);
    
        if(n <= 0) {
            printf("O valor de n deve ser maior que zero.\n");
        }
    } while(n <= 0);

    lista_primos(n, k);

    return 0;
}