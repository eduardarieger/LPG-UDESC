#include <stdio.h>

int maior_valor(int a, int b, int c) {
    if(a > b) {
        if(a > c) {
            return a;
        } else {
            return c;
        }
    }

    if(b > c) {
        return b;
    }

    return c;
}

int main() {
    int a, b, c;

    printf("Insira tres valores: ");
    scanf("%d%d%d", &a, &b, &c);

    printf("Maior valor: %d\n", maior_valor(a, b, c));
}