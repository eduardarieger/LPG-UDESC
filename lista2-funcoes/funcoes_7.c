#include <stdio.h>

int soma_especial(int n, int k, int x) {
    int somatorio = 0;

    x++; // prepara o termo para análise (exclui o termo de entrada da soma)
    while(n > 0) {
        /* caso k seja divisor de x, x é adicionado ao somatorio, n é diminuído,
        e adiciona-se k a x, garantindo que o próximo valor de x seja múltiplo de k */ 
        if(x % k == 0) {
            somatorio += x;
            n--;
            x += k;
        } else { 
            /* caso contrário, verifica-se se o resto da divisão entre eles é negativa, então adiciona-se
            (k + resto da divisão de x por k) a x, transformando-o no pŕoximo múltiplo mais perto de x.
            Se o resto for positivo, o mesmo valor é SUBTRAÍDO de k e adicionado a x */
            if(x % k > 0) {
                x += k + x % k;
            } else {
                x += k + x % k;
            }   
        }
    }

    return somatorio;
}

int main() {
    int n, k, x;

    printf("Insira os valores de n, k e x: ");
    scanf("%d%d%d", &n, &k, &x);

    printf("Somatorio: %d\n", soma_especial(n, k, x));

    return 0;
}