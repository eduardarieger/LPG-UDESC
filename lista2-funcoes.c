// A lista 2 foi desenvolvida inteiramente neste programa, sendo que cada exercício pertence a um caso da estrutura 'switch case' da função principal

#include <stdio.h>

// EXERCÍCIO 1
int tipo_triangulo(float x, float y, float z) {
    if(x + y > z && x + z > y && y + z > x) {
        if(x == y && x == z) {
            return 1;   // caso equilátero
        }
        if(x != y && x != z && y != z) {
            return 3; // caso escaleno
        }

        return 2;   // caso isóceles
    }
    return 0;   // não forma triângulo
}

// EXERCÍCIO 2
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

// EXERCÍCIO 3
int eh_digito(char x) {
    if(x >= 48 && x <= 57) {
        return 1;
    }

    return 0;
}

// EXERCÍCIO 4
int soma_impares(int x, int y) {
    int soma = 0;

    // caso x > y, troca os valores entre as variáveis (organizando termos para a etapa da soma)
    if(x > y) {
        x = x + y;
        y = x - y;
        x = x - y;
    }
    // prepara os valores para o loop de acordo com paridade 
    if(x % 2 == 0) {
        x++;
    } else {
        x += 2;
    }

    while(x < y) {
        soma += x;
        x += 2;
    }

    return soma;
}

// EXERCÍCIO 5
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

// EXERCÍCIO 6
int fibo(int n) {
    int n1 = 0, n2 = 1;

    for(int i = 1; i <= n; i++) {
        // trocando os valores entre os termos
        n1 = n1 + n2;
        n2 = n1 - n2;
        n1 = n1 - n2;

        // somando ao anterior (próximo valor)
        n2 += n1;
    }

    return n1;
}

// EXERCÍCIO 7
int soma_especial(int n, int k, int x) {
    int somatorio = 0;

    x++;    // prepara o termo para análise (exclui o termo de entrada da soma)
    while(n > 0) {
        /* caso k seja divisor de x, x é adicionado ao somatorio, n é diminuído,
        e adiciona-se k a x, garantindo que o próximo valor de x seja múltiplo de k */ 
        if(x % k == 0) {
            somatorio += x;
            n--;
            x += k;
        } else { 
        /* caso x não seja múltiplo de k, verifica-se se x é positivo. Assim,
        caso VERDADEIRO: subtraímos o resto da divisao de x por k, do valor de k e somamos a x (tornando-o múltiplo de k)
        caso FALSO: utilizamos o oposto de x para encontrar o resto da divisão de x por k - caso x + resto seja igual a k,
        o próximo termo múltiplo de k a partir de x é zero; caso x + resto seja maior que k, temos um múltiplo de k negativo!  */
            if(x > 0) {
                x += k - (x % k);
            } else {
                x = -x;
                if(x + (x % k) == k) {
                    x = 0;
                } else {
                    x = -x + (x % k);
                }
            } 
        }
    }

    return somatorio;
}

// EXERCÍCIO 8
int soma_iterativa(int n) {
    int soma = 0;

    while(n > 0) {
        soma += n;
        n--;
    }

    return soma;
}

int soma_recursiva(int n) {
    if(n == 1) {
        return 1;
    }

    return n + soma_recursiva(n-1);
}

// EXERCÍCIO 9
float serie_iterativa(int n) {
    float soma = 0;

    for(int i = 1; i <= n; i++) {
        soma += 1.0 / i;
    }

    return soma;
}

float serie_recursiva(int n) {
    if(n == 1) {
        return 1;
    }

    return 1.0 / n + serie_recursiva(n - 1);
}

// EXERCÍCIO 10
float somatorio_e_iterativo(int n) {
    float soma = 0;
    int fat = 1;

    for(int i = 0; i <= n; i++) {
        if(i != 0) {
            fat *= i;
        }
        soma += 1.0 / fat;
    }

    return soma;
}

float somatorio_e_recursivo(int n) {
    if(n == 0) {
        return 1;
    }

    int fat = 1;
    for(int i = 2; i <= n; i++) {
        fat *= i;
    }

    return 1.0 / fat + somatorio_e_recursivo(n - 1);
} 

// funções auxiliares escritas no final do arquivo
int valida_entrada_intervalo(int min, int max);
int valida_entrada_min(int min);
void pausa();
void limpa_terminal();

int main() {
    short opcao;

    do {
        limpa_terminal();   // "limpa" a visão do terminal em execução
        printf("====== MENU DE EXERCICIOS - LISTA 2 ======\n");
        printf("(1)  TIPO TRIANGULO\n");
        printf("(2)  MAIOR VALOR\n");
        printf("(3)  VERIFICA SE EH DIGITO\n");
        printf("(4)  SOMA IMPARES ENTRE NUMEROS\n");
        printf("(5)  N PRIMEIROS PRIMOS ACIMA DE K\n");
        printf("(6)  N PRIMEIROS TERMOS DE FIBONACCI\n");
        printf("(7)  SOMA N TERMOS MULTIPLOS DE K A PARTIR DE X\n");
        printf("(8)  SOMATORIO DE 1 A N\n");
        printf("(9)  SERIE HARMONICA\n");
        printf("(10) SOMATORIO DE e\n");

        printf("\n*Digite zero (0) para encerrar.\n\n");
        // entrada e validação da opção escolhida (repete caso incorreta):
        do {
            printf("Selecione o numero do exercicio: ");
            if(scanf("%hd", &opcao) != 1 || opcao < 0 || opcao > 10) {
                printf("Entrada invalida. Tente novamente.\n");
                
                while(getchar() != '\n');
                opcao = -1;
            }
        } while (opcao < 0 || opcao > 10);

        limpa_terminal();
        // executa uma das funções baseado na escolha do usuário:
        switch(opcao) {
            // EXERCÍCIO 1
            case 1: {
                float x, y, z;
                short validacao;
                
                printf("= TIPO TRIANGULO =\n");
                // loop com entrada dos valores dos lados e verificação da corretude dos mesmos
                do {
                    printf("Insira tres valores: ");
                    if(scanf("%f%f%f", &x, &y, &z) != 3 || x <= 0 || y <= 0 || z <= 0) {
                        printf("Entrada invalida. Tente novamente.\n");
                        // limpa buffer do teclado caso scanf não tenha lido
                        while(getchar() != '\n');
                        validacao = 0;
                    } else {
                        validacao = 1;
                    }
                } while(validacao == 0);

                // este bloco chama a função e envia uma saída conforme seu retorno
                switch(tipo_triangulo(x, y, z)) {
                    case 0:
                        printf("Os lados nao formam um triangulo.\n");
                        break;
                    case 1:
                        printf("Triangulo equilatero.\n");
                        break;
                    case 2:
                        printf("Triangulo isoceles.\n");
                        break;
                    case 3:
                        printf("Triangulo escaleno.\n");
                        break;
                    default:
                        printf("Ocorreu um erro. Tente novamente.\n");
                        break;
                }

                pausa();
                break;
            }
            // EXERCÍCIO 2
            case 2: {
                int a, b, c;
                short validacao;

                printf("= MAIOR VALOR =\n");

                printf("Insira tres valores: ");
                do {
                    if(scanf("%d%d%d", &a, &b, &c) != 3) {
                        printf("Entrada invalida. Tente novamente.\n");

                        while(getchar() != '\n');

                        validacao = 0;
                    } else {
                        validacao = 1;
                    }
                } while(validacao == 0);
                
                printf("Maior valor: %d\n", maior_valor(a, b, c));

                pausa();
                break;
            }
            // EXERCÍCIO 3
            case 3: {
                char x;
                int digito;

                while(getchar() != '\n');   // limpa buffer do teclado para garantir que usuário consiga digitar
                printf("= VERIFICA SE EH DIGITO =\n");
                printf("Digite um termo: ");
                scanf("%c", &x);

                if(eh_digito(x) == 1) {
                    digito = x - 48;
                    printf("%i eh um digito!\n", digito);
                } else {
                    printf("%c nao eh um digito\n", x);
                }
                
                pausa();
                break;
            }
            // EXERCÍCIO 4
            case 4: {
                int x, y;
                short validacao;

                printf("= SOMA IMPARES ENTRE NUMEROS =\n");

                printf("Insira os valores de x e de y: ");
                do {
                    if(scanf("%d%d", &x, &y) != 2) {
                        printf("Entrada invalida. Tente novamente.\n");

                        while(getchar() != '\n');
                        validacao = 0;
                    } else {
                        validacao = 1;
                    }
                } while(validacao == 0);

                printf("Soma: %i\n", soma_impares(x, y));
                
                pausa();
                break;
            }
            // EXERCÍCIO 5
            case 5: {
                int n, k;

                printf("= N PRIMEIROS PRIMOS ACIMA DE K =\n");
                do {
                    printf("Insira os valores de n e de k: ");
                    scanf("%d%d", &n, &k);
                
                    if(n <= 0) {
                        printf("O valor de n deve ser maior que zero.\n");
                    }
                } while(n <= 0);

                lista_primos(n, k);
                
                pausa();
                break;
            }
            // EXERCÍCIO 6
            case 6: {
                int n;

                printf("= N PRIMEIROS TERMOS DE FIBONACCI =\n");
                do {
                    printf("Insira o numero de termos da sequencia: ");
                    scanf("%d", &n);
                
                    if(n <= 0) {
                        printf("Valor invalido. Tente novamente.\n");
                    }
                } while(n <= 0);

                for(int i = 1; i <= n; i++) {
                    printf("%d ", fibo(i));
                }

                printf("\n");

                pausa();
                break;
            }
            // EXERCÍCIO 7
            case 7: {
                int n, k, x;
                short validacao;

                printf("= SOMA N TERMOS MULTIPLOS DE K A PARTIR DE X =\n");
                printf("Insira os valores de n, k e x: ");
                do {
                    if(scanf("%d%d%d", &n, &k, &x) != 3) {
                        printf("Entrada invalida. Tente novamente.\n");

                        while(getchar() != '\n');
                        validacao = 0;
                    } else {
                        validacao = 1;
                    }
                } while(validacao == 0);

                printf("Somatorio: %d\n", soma_especial(n, k, x));

                pausa();
                break;
            }
            // EXERCÍCIO 8
            case 8: {
                int n, versao;

                printf("= SOMATORIO DE 1 A N =\n");
                
                printf("Selecione FORMA DE CÁLCULO:\n");
                printf("(1) Função iterativa\n");
                printf("(2) Função recursiva\n");
                versao = valida_entrada_intervalo(1, 2);

                printf("Valor de n - ");
                n = valida_entrada_min(1);

                if(versao == 1) {
                    printf("%d\n", soma_iterativa(n));
                } else {
                    printf("%d\n", soma_recursiva(n));
                }

                pausa();
                break;
            }
            // EXERCÍCIO 9
            case 9: {
                int n;
                float serie;

                printf("= SERIE HARMONICA =\n");
                n = valida_entrada_min(1);

                int versao;
                printf("Escolha uma versão de calculo:\n");
                printf("(1) Iterativa\n");
                printf("(2) Recursiva\n");
                versao = valida_entrada_intervalo(1, 2);

                if(versao == 1) {
                    serie = serie_iterativa(n);
                } else {
                    serie = serie_recursiva(n);
                }

                printf("Resultado: %f\n", serie);

                pausa();
                break;
            }
            // EXERCÍCIO 10
            case 10: {
                int n, versao;
                float euler;

                printf("= SERIE HARMONICA =\n");
                n = valida_entrada_min(0);

                printf("Escolha uma versão de calculo:\n");
                printf("(1) Iterativa\n");
                printf("(2) Recursiva\n");
                versao = valida_entrada_intervalo(1, 2);

                if(versao == 1) {
                    euler = somatorio_e_iterativo(n);
                } else {
                    euler = somatorio_e_recursivo(n);
                }

                printf("Euler: %f\n", euler);

                pausa();
                break;
            }

            default:
                printf("Encerrando...\n");
                break;
        }
    } while (opcao != 0);  

    return 0;
}

// esta função impede entradas incorretas pelo usuário (exige valor minimo) - quando a entrada é única
int valida_entrada_min(int min) {
    short validacao;
    int n;

    do {
        printf("Digite o valor desejado: ");
        if(scanf("%d", &n) != 1 || n < min) {
            printf("Entrada invalida. Tente novamente.\n");
            
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    return n;
}

// esta função impede entradas incorretas pelo usuário (exige que valor pertença a um intervalo) - quando a entrada é única
int valida_entrada_intervalo(int min, int max) {
    short validacao;
    int n;

    do {
        printf("Digite o valor desejado: ");
        if(scanf("%d", &n) != 1 || n < min || n > max) {
            printf("Entrada invalida. Tente novamente.\n");
            
            while(getchar() != '\n');
            validacao = 0;
        } else {
            validacao = 1;
        }
    } while(validacao == 0);

    return n;
}

// esta pequena função "pausa" o programa para que o usuário observe o resultado antes de retornar ao menu
void pausa() {
    printf("\nAperte 'Enter' para retornar ao menu\n");
    getchar();  // limpa o buffer do teclado
    while(getchar() != '\n');   // aguarda o usuário pressionar 'enter'

    return;
}
// esta função "limpa" a visão do terminal, movendo o cursos pra cima
void limpa_terminal() {
    // \033[H move o cursor para o canto
    // \033[J limpa a tela a partir da posição do cursor
    printf("\033[H\033[J");
}