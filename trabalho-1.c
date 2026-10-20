#include <stdio.h>
#include <math.h>

#define MAX_CONJUNTOS 8
#define MAX_ELEMENTOS 10

// protótipos das funções utilizadas (escritas abaixo da função principal)
void inserir_dados(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]);
int remover_conjunto(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]);
int uniao_conjuntos(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_conjuntos[], int i_contador);
int interseccao(int i_contador, int i_conjuntos[], int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS]);
void mostrar_conjunto(int conjunto, int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]);
void mostrar_todos(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]);
void busca_valor(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]);
float calcula_media(int conjunto, int i_conjuntos[], int mat_conjuntos[][MAX_ELEMENTOS]);
float calcula_desvio(int conjunto, float media, int i_conjuntos[], int mat_conjuntos[][MAX_ELEMENTOS]);
int confirmar_sair();

// funções auxiliares
int menu();
int valida_entrada();
int escolher_conjunto(int i_contador);  // a função imprime os índices dos conjuntos existentes e recolhe o índice escolhido pelo usuário
int procura_igual(int chave, int conjunto, int i_conjuntos[], int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS]);
void esvazia_conjunto(int indice_conjunto, int mat_conjuntos[][MAX_ELEMENTOS], int i_conjuntos[]);
void retornar_menu();

int main() {
    int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS] = {0};
    int i_conjuntos[8] = {0}; // cada espaço do vetor representa a quantidade de elementos em cada conjunto
    float med[8] = {0};
    float std[8] = {0};
    int i_contador = 0, opcao;

    do {
        opcao = menu(); // a função imprime o menu na tela e recolhe a opção escolhida pelo usuário

        switch(opcao) {
            case 1: // cria um conjunto vazio
                if(i_contador < MAX_CONJUNTOS) {
                    i_contador++;
                    printf("Voce tem %d conjunto(s) criado(s)!\n\n", i_contador);
                } else {
                    printf("Ops! Parece que voce ja atingiu o numero maximo de conjuntos :c\n\n\n");
                }
                retornar_menu();
                break;

            case 2:
                inserir_dados(mat_conjuntos, i_contador, i_conjuntos);
                retornar_menu();
                break;

            case 3:
                i_contador -= remover_conjunto(mat_conjuntos, i_contador, i_conjuntos);
                // caso tudo corra bem, um conjunto será removido (função retorna 1) -> contador diminuirá
                // caso contrário, nenhum conjunto foi removido e a função retorna 0 -> mantém contador inalterado
                retornar_menu();
                break;

            case 4:
                i_contador += uniao_conjuntos(mat_conjuntos, i_conjuntos, i_contador);
                retornar_menu();
                break;

            case 5:
                i_contador += interseccao(i_contador, i_conjuntos, mat_conjuntos);
                // caso tudo corra bem, um novo conjunto será criado (função retorna 1) -> contador aumentará
                // caso contrário, nenhum conjunto foi criado e a função retorna 0 -> mantém contador inalterado
                retornar_menu();
                break;

            case 6: {
                short conjunto = escolher_conjunto(i_contador);
                mostrar_conjunto(conjunto, mat_conjuntos, i_contador, i_conjuntos);
            }
                retornar_menu();
                break;

            case 7:
                mostrar_todos(mat_conjuntos, i_contador, i_conjuntos);
                retornar_menu();
                break;

            case 8:
                busca_valor(mat_conjuntos, i_contador, i_conjuntos);
                retornar_menu();
                break;

            case 9: {
                short conjunto = escolher_conjunto(i_contador);
                // checa se os valores já foram calculados anteriormente verificando a existência da média (em caso de repetição da operação para um mesmo conjunto)
                if(med[conjunto] == 0) {
                    med[conjunto] = calcula_media(conjunto, i_conjuntos, mat_conjuntos);
                    std[conjunto] = calcula_desvio(conjunto, med[conjunto], i_conjuntos, mat_conjuntos);
                }

                printf("--- Dados do CONJUNTO %d ---\n", conjunto);
                printf("Media dos elementos -> %.2f\n", med[conjunto]);
                printf("Desvio padrao -> %.2f\n\n", std[conjunto]);
            }
                retornar_menu();
                break;

            case 10:    // etapa de confirmação antes de sair
                do {
                    opcao = confirmar_sair();
                    switch(opcao) {
                        case 0:
                            printf("Encerrando... Obrigada =3\n\n");
                            return 0;
                        case 1:
                            printf("Retornando ao menu...\n\n");
                            break;
                        default:
                            printf("Erro: opcao invalida. Tente novamente.\n");
                            break;
                    }
                } while(opcao != 1);

                break;

            default:
                printf("Erro: opcao invalida. Tente novamente\n");
        }

    } while(1);

    return 0;

}

void inserir_dados(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[])  {
    // se não houver nenhum conjunto criado -> early return
    if(i_contador == 0) {
        printf("Erro: nao ha conjuntos para inserir dados :(\n\n");
        return;
    }

    int indice_conjunto, escolha;
    printf("\n\n============== INSERINDO DADOS EM UM CONJUNTO ==============\n");
    mostrar_todos(mat_conjuntos, i_contador, i_conjuntos);
    indice_conjunto = escolher_conjunto(i_contador);

    // verificar se o conjunto NAO esta vazio
    if(i_conjuntos[indice_conjunto] != 0) { 
        printf("\nEsse conjunto ja apresenta alguns elementos! O que voce deseja?\n");
        printf("1 - Continuar acrescentando elementos\n");
        printf("2 - Adicionar elementos desde o comeco\n");
        // garantindo entrada correta (verificação de tipo e intervalo)
        do {
            escolha = valida_entrada();
            
            if(escolha != 1 && escolha != 2) {
                printf("Erro: opcao invalida. Tente novamente.\n");
                escolha = -1;
            }
        } while(escolha == -1);

        if(escolha == 2) {
            i_conjuntos[indice_conjunto] = 0; // zerar a qntd de elementos no conjunto
            esvazia_conjunto(indice_conjunto, mat_conjuntos, i_conjuntos);
        }
    } 


    printf("\n\n-> INSERINDO DADOS NO CONJUNTO %d\n", indice_conjunto);
    printf("\nALERTA: ao digitar zero, voce ira encerrar o processo!\n\n");

    int quantidade, elemento;
    while(i_conjuntos[indice_conjunto] < MAX_ELEMENTOS) {
        quantidade = i_conjuntos[indice_conjunto]; // guardar a quantidade de elementos que tem o conjunto

        printf("Digite o elemento numero %d: ", quantidade + 1);
        scanf("%d", &elemento);

        // conferindo se o usuário digitou zero, então finaliza inserção
        if(elemento == 0) {
            printf("\n\nResultado -> ");
            mostrar_conjunto(indice_conjunto, mat_conjuntos, i_contador, i_conjuntos);
            printf("\n");
            return; // retorna ao menu
        }

        // caso o elemento não seja zero, confere se há elementos iguais
        if(procura_igual(elemento, indice_conjunto, i_conjuntos, mat_conjuntos)) {
            printf("Ops! Parece que voce ja tem esse elemento nesse conjunto :c\n Tente escrever um diferente!\n\n");
        } else {
            mat_conjuntos[indice_conjunto][i_conjuntos[indice_conjunto]] = elemento; // colocando o numero digitado na matriz
            i_conjuntos[indice_conjunto]++; // incrementando a qntd de elementos no conjunto 
        }

    }

    if(i_conjuntos[indice_conjunto] == MAX_ELEMENTOS) {
        printf("\n\nParece que voce atingiu o numero maximo de elementos nesse conjunto! :c\n\n");
        return; // voltar para o menu 
    }
}

int remover_conjunto(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]) {
    // early return caso não existam conjuntos para remover
    if(i_contador == 0) {
        printf("Erro: nao existem conjuntos para remover!\n");
        return 0;
    }

    printf("======== REMOVENDO UM CONJUNTO ========\n");
    short conjunto;
    mostrar_todos(mat_conjuntos, i_contador, i_conjuntos);
    conjunto = escolher_conjunto(i_contador);

    // reorganiza matriz, sobrescrevendo o conjunto removido com os próximos conjuntos
    for(int m = conjunto + 1; m < i_contador; m++) {
        for(int n = 0; n < MAX_ELEMENTOS; n++) {
            mat_conjuntos[m - 1][n] = mat_conjuntos[m][n];
        }
        i_conjuntos[m - 1] = i_conjuntos[m];    // alterando/reorganizando a quantidade de elementos de cada conjunto
    }

    // esvazia último conjunto presente na matriz
    short ultimo_conjunto = i_contador - 1;
    esvazia_conjunto(ultimo_conjunto, mat_conjuntos, i_conjuntos);

    printf("Conjunto %hd removido com sucesso!\n\n", conjunto);

    return 1;
}

int uniao_conjuntos(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_conjuntos[], int i_contador) {
    // early return caso não existam conjuntos para realizar união
    if(i_contador == 0) {
        printf("\n\nErro: nao existem conjuntos para realizar a uniao!\n");
        return 0;
    }

    // caso em que ao criar o conjunto união, o limite de conjuntos é ultrapassado
    if(i_contador > MAX_CONJUNTOS) {
        printf("Erro: limite de conjuntos atingido!\n");
        printf("Remova um conjunto antes de realizar esta operacao...\n");
        return 0;
    }

    
    int indiceA, indiceB, indice_uniao;
    printf("\n\n============== UNIAO DE CONJUNTOS ==============\n\n");

    mostrar_todos(mat_conjuntos, i_contador, i_conjuntos);
    printf("Escolha o conjunto A - ");
    indiceA = escolher_conjunto(i_contador);
    printf("Escolha o conjunto B - ");
    indiceB = escolher_conjunto(i_contador);


    indice_uniao = i_contador; // novo conjunto vai no proximo indice livre

    // copia todos os elementos de A para o novo conjunto (união)
    for(int i = 0; i < i_conjuntos[indiceA]; i++) {
        mat_conjuntos[indice_uniao][i] = mat_conjuntos[indiceA][i];
        i_conjuntos[indice_uniao]++;
    }

    // adiciona os elementos de B que nao estao em A
    int elemento;
    for(int i = 0; (i < i_conjuntos[indiceB]) && (i_conjuntos[indice_uniao] < MAX_ELEMENTOS); i++) {
        elemento = mat_conjuntos[indiceB][i];
        if(!procura_igual(elemento, indiceA, i_conjuntos, mat_conjuntos)) {
            mat_conjuntos[indice_uniao][i_conjuntos[indice_uniao]] = elemento;
            i_conjuntos[indice_uniao]++;
        }
    }

    // mostra novo conjunto criado
    if(i_conjuntos[indice_uniao] == 0) {
        printf("\nConjunto (vazio) %d adicionado - uniao entre os conjuntos %d e %d\n\n", indice_uniao, indiceA, indiceB);
    } else {
        printf("\nConjunto %d adicionado - uniao entre os conjuntos %d e %d\n\n", indice_uniao, indiceA, indiceB);
    }
    mostrar_conjunto(indice_uniao, mat_conjuntos, i_contador + 1, i_conjuntos);
    
    return 1;
}

int interseccao(int i_contador, int i_conjuntos[], int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS]) {
    // se não houver nenhum conjunto criado -> early return
    if(i_contador == 0) {
        printf("\n\nErro: nao ha conjuntos para realizar a operacao :(\n\n");
        return 0;
    }
    
    if(i_contador == MAX_CONJUNTOS) {
        short opcao, validacao;
        printf("Erro: nao ha espaco suficiente para o conjunto resultante!\n");
        printf("Remova um conjunto antes de realizar esta operacao...\n");
        return 0;
    }

    short conjunto_A, conjunto_B;
    printf("======== INTERSECCAO ENTRE CONJUNTOS ========\n");
    mostrar_todos(mat_conjuntos, i_contador, i_conjuntos);
    printf("Escolha o conjunto A - ");
    conjunto_A = escolher_conjunto(i_contador);
    printf("Escolha o conjunto B - ");
    conjunto_B = escolher_conjunto(i_contador);

    // procura elementos iguais e os insere em um novo conjunto (intersecção entre A e B)
    int chave;
    short idx = i_conjuntos[i_contador];
    for(int i = 0; i < i_conjuntos[conjunto_A]; i++) {
        chave = mat_conjuntos[conjunto_A][i];
        if(procura_igual(chave, conjunto_B, i_conjuntos, mat_conjuntos)) {
            mat_conjuntos[i_contador][idx] = chave;
            idx++;
        }
    }
    i_conjuntos[i_contador] = idx;  // guarda numero de elementos do novo conjunto

    // imprime o conjunto resultante
    printf("\nConjunto %d adicionado - interseccao entre os conjuntos %d e %d\n\n", i_contador, conjunto_A, conjunto_B);
    mostrar_conjunto(i_contador, mat_conjuntos, i_contador + 1, i_conjuntos);
    
    return 1;
}

void mostrar_conjunto(int conjunto, int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]) {
    // early return caso conjunto selecionado não exista
    if(conjunto >= i_contador || conjunto < 0) {
        printf("Erro: este conjunto nao existe!\n");
        return;
    }

    // imprime apenas elementos não vazios do conjunto
    printf("Conjunto %d - {", conjunto);
    for(int n = 0; n < i_conjuntos[conjunto]; n++) {
        printf("%d", mat_conjuntos[conjunto][n]);
        if(n != i_conjuntos[conjunto] - 1) {
            printf(", ");
        }
    }
    printf("}\n");

    return;
}

void mostrar_todos(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]) {
    // se não houver nenhum conjunto criado -> early return
    if(i_contador == 0) {
        printf("Erro: nao ha conjuntos para mostrar :(\n\n");
        return;
    }

    printf("Conjuntos atuais:\n");
    for(int m = 0; m < i_contador; m++) {
        printf("Conjunto %d = ", m);

        if(i_conjuntos[m] != 0) {
            printf("{");
            for(int n = 0; n < i_conjuntos[m]; n++) { // imprime apenas a quantidade de elementos existentes no conjunto
                printf("%d", mat_conjuntos[m][n]);
                if(n != i_conjuntos[m] - 1) {
                    printf(", ");
                }
            }
            printf("}");
        } else {
            printf("vazio");    // se numero de elementos igual a zero -> conjunto vazio
        }
        printf("\n");
    }
    printf("\n");

    return;
}

void busca_valor(int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS], int i_contador, int i_conjuntos[]) {
    if(i_contador == 0) {
        printf("\n\nErro: nao existem conjuntos para realizar uma busca de valor!\n");
        return;
    }
    
    printf("\n\n ============== BUSCANDO UM VALOR ==============\n\n");
    int chave, cont = 0;

    printf("Digite o valor que deseja buscar nos conjuntos: ");
    chave = valida_entrada();

    printf("\n\nEste(s) conjunto(s) contem o valor %d: \n", chave);
    for(int i = 0; i < i_contador; i++) {
        for(int j = 0; j < i_conjuntos[i]; j++) {
            if(chave == mat_conjuntos[i][j]) {
                printf("-> Conjunto %d\n", i);
                cont++;
            }
        }
    }
    printf("\n");

    if(cont == 0) {
        printf("Esse valor nao esta em nenhum conjunto!\n\n");
    }

    return;
}

float calcula_media(int conjunto, int i_conjuntos[], int mat_conjuntos[][MAX_ELEMENTOS]) {
    float soma = 0;
    int n_elementos = i_conjuntos[conjunto];

    for(int i = 0; i < n_elementos; i++) {
        soma += mat_conjuntos[conjunto][i];
    }

    return soma / n_elementos;
}

float calcula_desvio(int conjunto, float media, int i_conjuntos[], int mat_conjuntos[][MAX_ELEMENTOS]) {
    int elem, n_elementos = i_conjuntos[conjunto];
    float radicando = 0;

    for(int i = 0; i < n_elementos; i++) {
        elem = mat_conjuntos[conjunto][i];
        radicando += pow(elem - media, 2);
    }
    radicando = radicando / n_elementos;

    return sqrt(radicando);
}

int confirmar_sair() {
    printf("\nTem certeza? Todos conjuntos serao perdidos!\n");
    printf("0 - SAIR DO PROGRAMA / 1 - VOLTAR AO MENU\n");

    return valida_entrada();
}

// FUNÇÕES AUXILIARES:
int menu() {
    short opcao, validacao;
    printf("=================== MENU - CONJUNTOS ===================\n");
    printf(" 1 - Criar um novo conjunto vazio\n");
    printf(" 2 - Inserir dados em um conjunto\n");
    printf(" 3 - Remover um conjunto\n");
    printf(" 4 - Fazer a uniao entre dois conjuntos\n");
    printf(" 5 - Fazer a interseccao entre dois conjuntos\n");
    printf(" 6 - Mostrar um conjunto\n");
    printf(" 7 - Mostrar todos os conjuntos\n");
    printf(" 8 - Busca por um valor\n");
    printf(" 9 - Calcular a madia e o desvio padrao de um conjunto\n");
    printf("10 - Sair do programa\n");
    printf("\n--- escolha uma das operacoes acima ---\n");
    // entrada do usuário
    opcao = valida_entrada();

    return opcao;
}
// garante entrada correta do usuário
int valida_entrada() {
    short opcao, validacao;

    do {
        validacao = 1;
        printf("> ");
        // verifica se a entrada foi lida (caso não, reinicia a leitura)
        if(scanf("%hd", &opcao) != 1) {
            printf("Erro: entrada invalida. Tente novamente.\n");

            while(getchar() != '\n');   // limpa caracteres armazenados no teclado
            validacao = 0;
        }
    } while(validacao == 0);

    return opcao;
}
// faz o processo de entrada de dados para selecionar um conjunto
int escolher_conjunto(int i_contador) {
    if(i_contador == 0) {
        printf("Erro: nao ha conjuntos para mostrar :(\n\n");
        return -1;
    }

    short conjunto, validacao;
    // imprimindo indices dos conjuntos existentes
    printf("Indices dos conjuntos disponiveis: ");
    for(int i = 0; i < i_contador; i++) {
        printf("%d", i);
        if(i != i_contador - 1) {
            printf(" / ");
        }
    }
    printf("\n");

    // loop que garante entrada correta (int >= 0 e dentro do intervalo adequado)
    do {
        validacao = 1;
        printf("Escolha um conjunto disponivel ");
        conjunto = valida_entrada();

        if(conjunto < 0 || conjunto >= i_contador) {
            printf("Erro: este conjunto nao existe!\n");
            validacao = 0;
        }
    } while(validacao == 0);

    return conjunto;
}
// procura elementos iguais em um conjunto
int procura_igual(int chave, int conjunto, int i_conjuntos[], int mat_conjuntos[MAX_CONJUNTOS][MAX_ELEMENTOS]) {
    for(int i = 0; i < i_conjuntos[conjunto]; i++) {
        if(mat_conjuntos[conjunto][i] == chave) {
            return 1;
        }
    }
    return 0;
}

void esvazia_conjunto(int indice_conjunto, int mat_conjuntos[][MAX_ELEMENTOS], int i_conjuntos[]) {
    short n_elementos = i_conjuntos[indice_conjunto];

    for(int n = 0; n < n_elementos; n++) {
        mat_conjuntos[indice_conjunto][n] = 0;
    }
    i_conjuntos[indice_conjunto] = 0;

    return;
}

void retornar_menu() {
    printf(" > Para retornar ao MENU, aperte ENTER\n");
    while(getchar() != '\n');
    getchar();
    printf("\n");
    return;
}