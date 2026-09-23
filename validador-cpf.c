#include <stdio.h>
#include <string.h>

int calcula_soma(char cpf[], int n) {
    int soma = 0;
    
    short limite;
    if(n == 10) {
        limite = 2;
    } else {
        limite = 3;
    }

    for(int i = 0; i <= n - limite; i++) {
        soma += (cpf[i] - '0') * (n - i);
    }

    return soma;
}

int compara_resto(int resto) {
    if(resto < 2) {
        return 0;
    }

    return 11 - resto;
}

int main() {
    char cpf[12];
    int resto, d1, d2;

    printf("Digite o CPF: ");
    scanf("%11s", cpf);

    // verifica nº de dígitos do cpf para poupar trabalho
    if(strlen(cpf) != 11) {
        printf("CPF invalido.\n");
        return 0;
    }

    // verificando se todos os digitos são iguais - CPF invalido
    short digitos_iguais = 0;
    for(int i = 1; i < 11; i++) {
        if(cpf[0] == cpf[i]) {
            digitos_iguais++;
        }
    }
    if(digitos_iguais == 10) {
        printf("CPF invalido.\n");
        return 0;
    }

    // calculando d1
    resto = calcula_soma(cpf, 10) % 11;
    d1 = compara_resto(resto);

    // calculando d2
    resto = (calcula_soma(cpf, 11) + d1 * 2) % 11;
    d2 = compara_resto(resto);

    // validando CPF
    if(d1 == (cpf[9] - '0') && d2 == (cpf[10] - '0')) {
        printf("CPF valido.\n");
    } else {
        printf("CPF invalido.\n");
    }

    return 0;
}
