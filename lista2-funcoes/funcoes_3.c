#include <stdio.h>

int eh_digito(char x) {
    if(x >= 48 && x <= 57) {
        return 1;
    }

    return 0;
}

int main() {
    char x;
    int digito;

    printf("Digite um termo: ");
    scanf("%c", &x);

    if(eh_digito(x) == 1) {
        digito = x - 48;
        printf("%i eh um digito!\n", digito);
    } else {
        printf("%c nao eh um digito\n", x);
    }

    return 0;
}