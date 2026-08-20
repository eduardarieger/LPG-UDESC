#include <stdio.h>

const double PI = 3.14159;

double serie_sin() {
    int n;
    double x, rad, somatorio = 0.0;

    printf("======= sen(x) - Serie de Taylor =======\n");
    printf("Digite o valor de x (em graus) e de n: ");
    scanf("%lf%d", &x, &n);

    rad = x / 180 * PI;

    long long int denominador = 1;
    double potencia = rad;
    int sinal = 1, fator = 2;

    for(int i = 0; i <= n; i++) {
        somatorio += (1.0 / denominador) * potencia * sinal;
        
        sinal *= (-1);
        denominador *= fator * (fator + 1); // OK
        potencia *= rad * rad;  // OK

        fator += 2;
    }

    printf("Resultado = %.4lf\n", somatorio);
}

int main() {
    serie_sin();

    return 0;
}

