#include <stdio.h>

const double PI = 3.14159;

double serie_sin(int n, float rad) {    // o tipo da função é baseado no tipo do valor que ela retorna
    double potencia = rad, denominador = 1, somatorio = 0.0;    // as variáveis são do tipo double para que aceitem números grandes e garantir maior precisão
    int sinal = 1;

    // o contador serve, também, como auxiliar para o cálculo da sequência, iniciando em 2 e crescendo de 2 em 2 (por isso termina em 2 + 2n)
    for(int i = 2; i <= 2 + 2 * n; i = i + 2) { 
        somatorio += (1.0 / denominador) * potencia * sinal;    // cada termo da expressão é calculado separadamente para, então, operarem juntos
        
        denominador *= i * (i + 1); // o resultado da potenciação de x é acumulado para evitar recalculá-lo do início a cada repetição
        potencia *= rad * rad;  // o fatorial é acumulado a partir da mesma ideia da potenciação
        sinal *= (-1);  // troca sinal para a próxima iteração
    }

    return somatorio;
}

// os aspectos desta função são muito semelhantes aos da função anterior
double serie_cos(int n, float rad) {
    int sinal = 1;
    double denominador = 1, potencia = 1, somatorio = 0.0;

    // assim como na função anterior, o contador serve como auxiliar para o cálculo da sequência, crescendo de 2 em 2 (por isso termina em 2n)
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
    float x, rad, sin, cos;

    printf("= Funções Trigonométricas - Serie de Taylor =\n");
    printf("Digite o valor de x (em graus) e de n: ");
    scanf("%f%d", &x, &n);

    // converte o valor de x em radianos
    rad = x / 180 * PI;

    // guardando os valores em variáveis para não precisar ficar recalculando a cada necessidade (estruturas de seleção a seguir)
    sin = serie_sin(n,rad);
    cos = serie_cos(n,rad);

    // evita que a imprecisão do tipo float gere um "zero negativo", "limpando" possíveis casas decimais irrelevantes
    if(sin > -0.00001 && sin < 0.00001) // a comparação foi feita dessa maneira por conta da imprecisão das casas decimais do tipo float
        sin = 0.0;
    if(cos > -0.00001 && cos < 0.00001)
        cos = 0.0;

    printf("Resultados para n = %i:\n", n);
    printf("sen(%.f) = %.4f\n", x, sin);
    printf("cos(%.f) = %.4f\n", x, cos);

    // evitando divisão por zero (valor da tangente não existe em 90 ou 270 graus)
    if(cos == 0) {
        printf("tg(%.f) = %s\n", x, "inexiste");
    } else {
        if(sin / cos > -0.00001 && sin / cos < 0.00001) // evitando "zero negativo" caso tg = 0
            printf("tg(%.f) = %.4f\n", x, 0.0);
    }

    return 0;
}



// double serie_sin(int n, float rad) {
//     double potencia = rad, denominador = 1, somatorio = 0.0;
//     int sinal = 1, fator = 2;

//     for(int i = 0; i <= n; i++) {
//         somatorio += (1.0 / denominador) * potencia * sinal;
        
//         sinal *= (-1);
//         denominador *= fator * (fator + 1);
//         potencia *= rad * rad;

//         fator += 2;
//     }

//     return somatorio;
// }

