#include <stdio.h>

const double PI = 3.14159;

void serie_sin() {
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
        denominador *= fator * (fator + 1);
        potencia *= rad * rad;

        fator += 2;
    }

    printf("Resultado = %.4lf\n", somatorio);

    return;
}

void serie_cos(){
    int n;
    double x, rad, somatorio = 0.0;

    printf("Digite o valor de x (em graus) e de n: ");
    scanf("%lf%d", &x, &n);

    rad = x / 180.0 * PI;

    int sinal = 1;
    double denominador = 1, potencia = 1;

    for(int i = 0; i <= 2 * n; i += 2) {
        somatorio += 1.0 / denominador * potencia * sinal;

        potencia *= rad * rad;
        denominador *= (i + 1) * (i + 2);
        sinal *= (-1);
    }

    printf("Resultado: %.4lf\n", somatorio);

    return;
}

int main() {
    serie_cos();

    return 0;
}

