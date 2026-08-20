#include <stdio.h>

const double PI = 3.14159;

double serie_sin(int n, float rad) {
    double potencia = rad, denominador = 1, somatorio = 0.0;
    int sinal = 1, fator = 2;

    for(int i = 0; i <= n; i++) {
        somatorio += (1.0 / denominador) * potencia * sinal;
        
        sinal *= (-1);
        denominador *= fator * (fator + 1);
        potencia *= rad * rad;

        fator += 2;
    }

    return somatorio;
}

double serie_cos(int n, float rad) {
    int sinal = 1;
    double denominador = 1, potencia = 1, somatorio = 0.0;

    for(int i = 0; i <= 2 * n; i += 2) {
        somatorio += 1.0 / denominador * potencia * sinal;

        potencia *= rad * rad;
        denominador *= (i + 1) * (i + 2);
        sinal *= (-1);
    }

    return somatorio;
}

int main() {
    int n;
    float x, rad;

    printf("= Funções Trigonométricas - Serie de Taylor =\n");
    printf("Digite o valor de x (em graus) e de n: ");
    scanf("%f%d", &x, &n);


    rad = x / 180 * PI;

    printf("Resultados para n = %i:\n", n);
    printf("sen(%.f) = %.4lf\n", x, serie_sin(n,rad));
    printf("cos(%.f) = %.4lf\n", x, serie_cos(n,rad));
    printf("tg(%.f) = %.4lf\n", x, serie_sin(n,rad) / serie_cos(n, rad));

    return 0;
}

