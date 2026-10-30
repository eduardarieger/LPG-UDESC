#include <stdio.h>

#define TAMANHO_MAX 40

int conta_caracteres(char *str) {
    int tamanho = 0;

    while((*(str + tamanho) != '\n') && tamanho < TAMANHO_MAX) {
        tamanho++;
    }
    return tamanho;
}

int le_entrada(char *str, int *tamanho_s1) {
    fgets(str, TAMANHO_MAX + 1, stdin);
    
    *tamanho_s1 = conta_caracteres(str);
    // caso o usuário tenha excedido o limite de caracteres
    if((*tamanho_s1 == TAMANHO_MAX) && getchar() != '\n') {
        printf("\nERRO: voce ultrapassou o numero maximo de caracteres.\n");
        printf("Tente novamente...\n");
        while(getchar() != '\n');   // limpa caracteres extras do buffer
    
        return 1;   // retorna "verdadeiro" para continuar loop de entrada
    }

    *(str + *tamanho_s1) = '\0';    // substitui possível '\n' da função fgets()

    return 0;   // retorna "falso" para parar loop de entrada
}

void substitui_asterisco(char *str, int tamanho_str) {
    int i = 0;
    while(1) {
        if(*(str + i) == '\0') {
            *(str + i) = '*';
            break;
        }
        *(str + i) = '*';
        i++;
    }
    return;
}

void concatena(char *s1, char *s2, int *tamanho_s1, int tamanho_s2) {
    if(*tamanho_s1 + tamanho_s2 + 1 > TAMANHO_MAX) {
        printf("\nERRO: nao ha espaco suficiente para concatenar as strings.\n");
        return;
    }
    
    char *fim_s1 = s1 + *tamanho_s1;
    *fim_s1 = ' ';  // adiciona espaço entre as strings
    for(int i = 1; i <= tamanho_s2 + 1; i++) {
        *(fim_s1 + i) = *(s2 + (i - 1));
    }

    *tamanho_s1 += tamanho_s2 + 1;

    substitui_asterisco(s2, tamanho_s2);

    return;
}

int main() {
    char string1[TAMANHO_MAX + 1], string2[TAMANHO_MAX + 1];
    char *s1 = string1, *s2 = string2;
    
    // entrada das frases
    int tamanho_s1, tamanho_s2;
    do {
        printf("Escreva a frase 1 -> ");
    } while(le_entrada(s1, &tamanho_s1));

    do {
        printf("Escreva a frase 2 -> ");
    } while(le_entrada(s2, &tamanho_s2));

    concatena(s1, s2, &tamanho_s1, tamanho_s2);

    printf("\nRESULTADO\n");
    printf("String 1: %s\n", s1);
    printf("String 2: %s\n", s2);

    return 0;
}