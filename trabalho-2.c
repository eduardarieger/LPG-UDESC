// TRABALHO REALIZADO EM DUPLA POR: Eduarda Rieger Severo e Karen Fagundes dos Santos.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_STR 50

// usando typedef para não precisar ficar escrevendo "struct Data" toda vez que se declarar uma variável desse tipo
typedef struct Data {
    int dia, mes, ano;
} Data;

typedef struct Horario {
    int hora, minuto;
} Horario;

typedef struct Evento {
    Data data;
    Horario horario_inicial;
    Horario horario_final;
    char descricao[TAM_STR];
    char local[TAM_STR];
} Evento;

//FUNCÕES AUXILIARES "GERAIS":
void menu();
int seleciona_opcao(int *opcao, int min, int max);
void limpar_tela();
void pausa_programa(int n);
void limpa_buffer();
// FUNÇÕES QUE COMPÕEM AS PRINCIPAIS:
int valida_data(Data d);
void le_data(Data *p);
int valida_horario(Horario h);
void le_horario(Horario *p);
int horarioEmMinutos(Horario h);
void le_evento(Evento *e);
int verifica_sobreposicaoEventos(Evento e1, Evento e2);
int compara_eventos(Evento e1, Evento e2);
void ordenar_eventos(Evento *e, int n);
void imprime_evento(Evento *e);
int compara_datas(const Data *x, const Data *y);
int compara_descricao(const char *chave, const char *descricao);
// FUNÇÃO QUE ESCREVE NO ARQUIVO:
int salva_eventos(FILE *arquivo, Evento *agenda, int *qtd);
// FUNÇÕES QUE LEEM O ARQUIVO:
void avanca_linha(FILE *arquivo);
void carrega_data(Data *data, FILE *arquivo);
void carrega_horario(Horario *hora, FILE *arquivo);
void carrega_string(char *string, FILE *arquivo);
void carrega_evento(Evento *agenda, FILE *arquivo);
void carrega_agenda(int *qtd, Evento **agenda, FILE *arquivo);
//FUNÇÕES PRINCIPAIS:
void cadastra_evento(Evento **agenda, int *qtd);
void mostrar_todos(Evento *e, int n);
void mostra_eventos_data(int *qtd, Evento *agenda);
void mostra_eventos_descricao(int *qtd, Evento *agenda);
void remover(Evento **agenda, int *qtd);
int sair();

void main() {
    Evento *agenda;
    int qtd = 0; //começando com zero eventos 
    FILE *arquivo = fopen("agenda-divas.txt", "r");

    // parte inicial (verificando existência do arquivo / carregando dados)
    if(arquivo == NULL) {
        agenda = NULL; 
    } else {
        carrega_agenda(&qtd, &agenda, arquivo);
        fclose(arquivo);
    }

    int opcao = 1;
    while(opcao > 0) {
        limpar_tela();
        menu();
        while(seleciona_opcao(&opcao, 1, 6));
        switch(opcao) {
            case 1:
                cadastra_evento(&agenda, &qtd);
                pausa_programa(1);
                break;
            case 2:
                printf("\n~~~~~~~~~ SEUS EVENTOS ~~~~~~~~~\n\n");
                mostrar_todos(agenda, qtd); 
                pausa_programa(2);
                break;
            case 3:
                mostra_eventos_data(&qtd, agenda);
                pausa_programa(2);
                break;
            case 4:
                mostra_eventos_descricao(&qtd, agenda);
                pausa_programa(1);
                break;
            case 5:
                remover(&agenda, &qtd);
                pausa_programa(2);
                break;
            case 6:
            // confirmação de saída
                if(sair()) {
                    printf("\nSalvando eventos...\n");
                    opcao = salva_eventos(arquivo, agenda, &qtd);
                }
                break;
            default:
                printf("Ops! Opcao invalida! Tente novamente.\n\n");
                break;
        }
    }
    printf("Ate mais!! :]\n");
    free(agenda);
}

// FUNÇÕES:
void menu() {
    printf("---------- AGENDA DE EVENTOS ^.^ ----------\n");
    printf("          por Eduarda e Karen <3          \n\n");
    printf("Bem-vindo(a) ao MENU, o que voce gostaria de fazer?\n");
    printf("  > 1 - Cadastrar novo evento;\n");
    printf("  > 2 - Mostrar todos os eventos;\n");
    printf("  > 3 - Mostrar eventos de acordo com uma data;\n");
    printf("  > 4 - Mostrar eventos de acordo com uma descricao;\n");
    printf("  > 5 - Remover um evento;\n");
    printf("  > 6 - Sair\n");
    printf("      > ");
}
int seleciona_opcao(int *opcao, int min, int max) {
    printf("> ");
    if(scanf("%d", opcao) != 1) {
        printf("Erro: entrada invalida\n");
        return 1;
    }

    if(*opcao < min || *opcao > max) {
        printf("Erro: opcao invalida\n");
        return 1;
    }

    return 0;
}
// função para limpar o local de execução do programa, deixando-o visualmente mais flúido
void limpar_tela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
// função que pausa o andamento dos comandos para que o usuário observe as alterações:
void pausa_programa(int n) {
    printf("\nPressione 'enter' para voltar ao menu :3\n");
    for(int i = 0; i < n; i++) {
        while(getchar() != '\n');
    }
}
// limpa caracteres na "memória" do teclado
void limpa_buffer() {
    while(getchar() != '\n');
}
int valida_data(Data d) {
    if(d.ano < 0)
        return 0;
    if(d.mes < 1 || d.mes > 12)
        return 0;
    if(d.dia < 1 || d.dia > 31)
        return 0;

    // analisando fevereiro em ano bissexto
    if(d.mes == 2) {
        if(d.ano % 4 == 0) {
            if(d.ano % 100 != 0 || d.ano % 400 == 0) {
                if(d.dia > 29) {
                    return 0;
                }
            }
        }
        if(d.dia > 28) 
            return 0;
    }
    
    // meses com 30-31 dias
    if(d.mes < 6) {
        if(d.mes % 2 == 0) { 
            if(d.dia > 30) {
                return 0;
            }
        }
    } else {
        if(d.mes % 2 != 0) {
            if(d.dia > 30) {
                return 0;
            }
        }
    }

    return 1;
}
void le_data(Data *p) {
    do {
        printf("- Digite o dia: ");
        scanf("%d", &p->dia);
        printf("- Digite o mes: ");
        scanf("%d", &p->mes);
        printf("- Digite o ano: ");
        scanf("%d", &p->ano);

        if(valida_data(*p) == 0) {
            printf("\n\nData invalida! Digite novamente\n\n");
        }
    } while(valida_data(*p) == 0);
}
int valida_horario(Horario h) {
    if((h.hora >= 0 && h.hora <= 23) && (h.minuto >= 0 && h.minuto <= 59)) 
        return 1;
    else 
        return 0;   
}
void le_horario(Horario *p) {
    int validacao;
    do {
        validacao = 1;
        printf("- Digite as horas: ");
        scanf("%d", &p->hora);
        printf("- Digite os minutos: ");
        scanf("%d", &p->minuto);

        if(valida_horario(*p) == 0) {
            printf("\n\nHorario invalido! Digite novamente\n\n");
            validacao = 0;
        }
    } while(validacao == 0);
}
int horarioEmMinutos(Horario h) {
    int minutos_totais;
    minutos_totais = (h.hora * 60) + h.minuto;
    return minutos_totais;
}
void le_evento(Evento *e) {
    printf("> Data: \n\n");
    le_data(&e->data);

    int inicio, fim;
    printf("\n> Horario inicial: \n\n");
    le_horario(&e->horario_inicial);
    //garantindo que horario final vem dps do horario inicial
    do {
        printf("\n> Horario final: \n\n");
        le_horario(&e->horario_final);
        inicio = horarioEmMinutos(e->horario_inicial);
        fim = horarioEmMinutos(e->horario_final);
        if(fim <= inicio) {
            printf("\nALERTA: O horario final deve ser depois do horario inicial!\n\n");
        }
    } while (fim <= inicio);
    
    limpa_buffer();
    printf("\n> Descricao: ");
    fgets(e->descricao, TAM_STR, stdin);
    //saber a posição do "\n" e trocá-lo por "\0", caso nao encontre '\n' significa que a string digitada foi maior do que o limite
    int posicao;
    posicao = strcspn(e->descricao, "\n");
    if(e->descricao[posicao] == '\n') {
        e->descricao[posicao] = '\0';
    } else {
        limpa_buffer();
    }

    printf("\n> Local: ");
    fgets(e->local, sizeof(e->local), stdin);
    posicao = strcspn(e->local, "\n");
    if(e->local[posicao] == '\n') {
        e->local[posicao] = '\0';
    } else {
        limpa_buffer();
    }
}
int verifica_sobreposicaoEventos(Evento e1, Evento e2) {
    int e1_inicio = horarioEmMinutos(e1.horario_inicial);
    int e1_final = horarioEmMinutos(e1.horario_final);
    int e2_inicio = horarioEmMinutos(e2.horario_inicial);
    int e2_final = horarioEmMinutos(e2.horario_final);

    if(e1.data.dia == e2.data.dia && e1.data.mes == e2.data.mes && e1.data.ano == e2.data.ano) {
        if(e2_final <= e1_inicio || e2_inicio >= e1_final) {
            return 0; // sem sobreposição de horários
        } else {
            return 1; // ha sobreposicao, mostrar alerta
        }
    } else {
        return 0; // sem sobreposicao de dia 
    }
}
int compara_eventos(Evento e1, Evento e2) {
    if(e1.data.ano != e2.data.ano) {
        return e1.data.ano > e2.data.ano; // retorna 1 se e1 vem dps de e2, retorna 0 caso contrario
    }
    if(e1.data.mes != e2.data.mes) {
        return e1.data.mes > e2.data.mes;
    }
    if(e1.data.dia != e2.data.dia) {
        return e1.data.dia > e2.data.dia;
    }
    return horarioEmMinutos(e1.horario_inicial) > horarioEmMinutos(e2.horario_inicial); 
}
void ordenar_eventos(Evento *e, int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - 1; j++) {
            if(compara_eventos(e[j], e[j+1])) {
                Evento aux;
                aux = e[j];
                e[j] = e[j+1];
                e[j+1] = aux;
            }
        }
    }
}
void imprime_evento(Evento *e) {
   printf("%02d/%02d/%04d | %02d:%02d  | %02d:%02d  | %-20.20s | %s\n",  
                                                        (*e).data.dia, (*e).data.mes, (*e).data.ano, 
                                                        (*e).horario_inicial.hora, (*e).horario_inicial.minuto, 
                                                        (*e).horario_final.hora, (*e).horario_final.minuto, 
                                                        (*e).descricao,
                                                        (*e).local);
}
int compara_datas(const Data *x, const Data *y) {
    if((*x).dia == (*y).dia &&
        (*x).mes == (*y).mes &&
        (*x).ano == (*y).ano) {
            return 1;
        }
    return 0;
}
int compara_descricao(const char *chave, const char *descricao) {
    if(strlen(chave) < 1) {
        return 0;
    }
    char *resultado = strstr(descricao, chave);
    if(resultado != NULL) {
        return 1;
    }    
    return 0;
}
int salva_eventos(FILE *arquivo, Evento *agenda, int *qtd) {
    arquivo = fopen("agenda-divas.txt", "w");

    if(arquivo == NULL) {
        perror("Erro: falha ao abrir arquivo.\n");
        return 1;
    }

    fprintf(arquivo, "%d\n\n", *qtd);
    for(int i = 0; i < *qtd; i++) {
        fprintf(arquivo, "%02d/%02d/%04d\n",
                            agenda[i].data.dia,
                            agenda[i].data.mes,
                            agenda[i].data.ano);
        fprintf(arquivo, "Horario inicio - %02d:%02d\n",
                            agenda[i].horario_inicial.hora,
                            agenda[i].horario_inicial.minuto);
        fprintf(arquivo, "Horario fim - %02d:%02d\n",
                            agenda[i].horario_final.hora,
                            agenda[i].horario_final.minuto);
        fprintf(arquivo, "Descricao - %s\n",
                            agenda[i].descricao);
        fprintf(arquivo, "Local - %s\n\n",
                            agenda[i].local);
    }

    fclose(arquivo);
    return 0;
}
void avanca_linha(FILE *arquivo) {
    int temp;
    do {
        temp = fgetc(arquivo);
    } while(temp != '\n' && temp != EOF);
}
void carrega_data(Data *data, FILE *arquivo) {
    fscanf(arquivo, "%d/%d/%d", &data->dia, &data->mes, &data->ano);
    avanca_linha(arquivo);
}
void carrega_horario(Horario *hora, FILE *arquivo) {
    char linha[30];
    fgets(linha, 30, arquivo);    // lê toda a string
    char *p = strchr(linha, '-');   // encontra '-' para começar a ler o horário
    sscanf(p + 2, "%d:%d", &hora->hora, &hora->minuto); // lê o horário a partir do sinal

}
void carrega_string(char *string, FILE *arquivo) {
    char linha[100];
    fgets(linha, 100, arquivo);

    char *p = strchr(linha, '-') + 2;
    
    char descricao[50];
    int i = 0;
    while(*(p + i) != '\n') {
        descricao[i] = *(p + i);
        i++;
    }
    descricao[i] = '\0';
   
    strcpy(string, descricao);
}
void carrega_evento(Evento *agenda, FILE *arquivo) {
    carrega_data(&(*agenda).data, arquivo);
    carrega_horario(&(*agenda).horario_inicial, arquivo);
    carrega_horario(&(*agenda).horario_final, arquivo);
    carrega_string(agenda->descricao, arquivo);
    carrega_string(agenda->local, arquivo);
}
void carrega_agenda(int *qtd, Evento **agenda, FILE *arquivo) {
    fscanf(arquivo, "%d", qtd);
    *agenda = malloc((*qtd) * sizeof(Evento)); // alocando espaço para o numero de eventos preexistentes
    avanca_linha(arquivo);
    for(int i = 0; i < *qtd; i++) {
        carrega_evento(&(*agenda)[i], arquivo);
        avanca_linha(arquivo);
    }
}
void cadastra_evento(Evento **agenda, int *qtd) {
    printf("\n~~~~~~~~~~ CADASTRANDO NOVO EVENTO ~~~~~~~~~~\n\n");
    // declarando um novo evento e adicionando suas informações
    Evento e_novo;
    le_evento(&e_novo); 
    for(int i = 0; i < *qtd; i++) {
        if(verifica_sobreposicaoEventos(e_novo, (*agenda)[i])) {
            printf("\nALERTA: Parece que voce ja tem um evento acontecendo nesse momento!\nAltere o horario ou remova o evento ja existente ;)\n\n");
            return; 
        }
    }

    //declarando variavel temporaria para evitar vazamento de memória (perder eventos ja cadastrados caso o realloc falhe)
    Evento *temp;
    temp = (Evento *)realloc(*agenda, (*qtd + 1) *sizeof(Evento));

    if(temp == NULL) {
        printf("ALERTA: sem memoria para cadastrar novo evento! :c\n\n"); 
        return;
    } else {
        *agenda = temp; // pode ser o mesmo endereço (do primeiro evento) anterior ou um novo
    }

    (*agenda)[*qtd] = e_novo; // copiando novo evento na ultima posição diposnível do vetor 
    (*qtd)++; // add quantidade de eventos

    ordenar_eventos(*agenda, *qtd);
    printf("\n> Cadastro finalizado com sucesso!\n");
}
void mostrar_todos(Evento *e, int n) {
    //conferindo se agenda esta vazia ou não
    if(n == 0) {
        printf("AVISO: Parece que sua agenda esta vazia! Que tal adicionar alguns eventos nela? ^^ \n\n");
        return;
    }

    printf("%-10s | %-6s | %-6s | %-20s | %s\n",
       "Data", "Inicio", "Final", "Evento", "Local");
    printf("-----------+--------+--------+----------------------+-----------\n");
    for(int i = 0; i < n; i++) {
        imprime_evento(&e[i]);
    }
    printf("\n");
}
void mostra_eventos_data(int *qtd, Evento *agenda) {
    printf("\n~~~~~~~~~~ PROCURANDO EVENTO ~~~~~~~~~~\n\n");
    Data data;
    le_data(&data);

    int n = 0;
    printf("\n> Eventos em %02d/%02d/%04d,\n\n", data.dia, data.mes, data.ano);
    for(int i = 0; i < *qtd; i++) {
        if(compara_datas(&(agenda + i)->data, &data)) {
            n++;
            imprime_evento(&agenda[i]);
            printf("\n");
        }
    }
    if(n == 0) {
        printf("Nao ha evento listado para este dia...\n\n");
    }
}
void mostra_eventos_descricao(int *qtd, Evento *agenda) {
    printf("\n~~~~~~~~~~ PROCURANDO EVENTO ~~~~~~~~~~\n\n");
    char chave[50];
    limpa_buffer();
    printf("Digite uma palavra/frase para buscar o evento > ");
    fgets(chave, 50, stdin);
    // substituindo o "\n" lido (caso exista):
    chave[strcspn(chave, "\n")] = '\0';

    printf("\n> Eventos com '%s'\n", chave);
    int existe = 0;
    for(int i = 0; i < *qtd; i++) {
        if(compara_descricao(chave, agenda[i].descricao)) {
            imprime_evento(&agenda[i]);
            existe = 1;
        }
    }

    if(!existe) {
        printf("> Nenhum evento encontrado...\n");
    }
}
void remover(Evento **agenda, int *qtd) {
    printf("\n~~~~~~~~~~ REMOVENDO UM EVENTO ~~~~~~~~~~\n\n");

    //verificando se a agenda nao está vazia
    if(*qtd == 0) {
        printf("\n\nParece que sua agenda esta vazia, nao ha eventos para voce remover!\n\n");
        return;
    }

    Data d;
    Horario h;

    printf("Aqui estao todos os eventos da sua agenda: \n");
    mostrar_todos(*agenda, *qtd);
    printf("\n\n- Digite a data do evento que deseja remover: \n");
    le_data(&d);
    printf("Digite o horario de inicio do evento: \n");
    le_horario(&h);

    int posicao = -1; // variavel para guarda posição a ser removida
    for(int i = 0; i < *qtd; i++) {
        if((*agenda)[i].data.dia == d.dia && (*agenda)[i].data.mes == d.mes && (*agenda)[i].data.ano == d.ano && (*agenda)[i].horario_inicial.hora == h.hora && (*agenda)[i].horario_inicial.minuto == h.minuto  ) {
            posicao = i;
            break;
        }
    }

    if(posicao == -1) {
        printf("\n\nEvento nao encontrado!\n\n");
        return;
    }

    for(int j = posicao; j < *qtd - 1; j++) {
        (*agenda)[j] = (*agenda)[j + 1]; // sobrescrevendo vetores
    }
    (*qtd)--;

    if(*qtd == 0) {
        free(*agenda);
        *agenda = NULL;
    } else {
        Evento *temp;
        temp = (Evento *)realloc(*agenda, *qtd *sizeof(Evento));

        if(temp != NULL) {
            *agenda = temp;
        
        }
    }

    printf("\nEvento removido com sucesso!!\n");
}
int sair() {
    int opcao;
    printf("\nTem certeza de que deseja sair?\n"
            "(Seus dados serao salvos)\n");
    printf("0 - NAO\n1 - SIM\n");

    while(seleciona_opcao(&opcao, 0, 1));

    return opcao;
}