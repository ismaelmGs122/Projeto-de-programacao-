#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "structs.h"
#include "licencas.h"
//permite ao admin adicionar uma nova licenca no sistema pedindo todos os dados necessario 
void adicionar_licenca(Licenca **lista, int *next_id) {
    char buf[100];
    int opcao;

    Licenca *nova = (Licenca *)malloc(sizeof(Licenca));
    if (nova == NULL) { printf("ERRO: memoria insuficiente\n"); return; }

    nova->id = (*next_id)++;
    nova->postos_usados = 0;
    nova->estado = ATIVA;
    nova->atribuicao = NULL;
    nova->seguinte = NULL;

    printf("Nome do produto: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    strncpy(nova->nome_produto, buf, sizeof(nova->nome_produto) - 1);

    printf("Fabricante: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    strncpy(nova->fabricante, buf, sizeof(nova->fabricante) - 1);

    printf("Tipo:\n1. Perpetua\n2. Subscricao anual\n3. OEM\n4. Educacional\nOpcao: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &opcao);
    switch (opcao) {
        case 1: nova->tipo = PERPETUA; break;
        case 2: nova->tipo = SUBSCRICAO_ANUAL; break;
        case 3: nova->tipo = OEM; break;
        case 4: nova->tipo = EDUCACIONAL; break;
        default: nova->tipo = PERPETUA; break;
    }

    printf("Chave atribuida: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    strncpy(nova->chave_atri, buf, sizeof(nova->chave_atri) - 1);

    printf("Numero de postos: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &nova->num_de_postos);

    printf("Data de aquisicao:\n");
    printf("Dia: "); fgets(buf, sizeof(buf), stdin); sscanf(buf, "%d", &nova->data_de_aq.dia);
    printf("Mes: "); fgets(buf, sizeof(buf), stdin); sscanf(buf, "%d", &nova->data_de_aq.mes);
    printf("Ano: "); fgets(buf, sizeof(buf), stdin); sscanf(buf, "%d", &nova->data_de_aq.ano);

    printf("Data de validade:\n");
    printf("Dia: "); fgets(buf, sizeof(buf), stdin); sscanf(buf, "%d", &nova->data_de_val.dia);
    printf("Mes: "); fgets(buf, sizeof(buf), stdin); sscanf(buf, "%d", &nova->data_de_val.mes);
    printf("Ano: "); fgets(buf, sizeof(buf), stdin); sscanf(buf, "%d", &nova->data_de_val.ano);

    printf("Custo: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%f", &nova->custo);

    if (*lista == NULL) {
        *lista = nova;
    } else {
        Licenca *atual = *lista;
        while (atual->seguinte != NULL) atual = atual->seguinte;
        atual->seguinte = nova;
    }
}


//guarda todas as licencas da lista ligada  no ficheiro binario 
void guardar_licenca(Licenca *lista){
    FILE *fp=fopen(FICHEIRO_LICENCAS,"wb");
    if(fp==NULL){
        printf("ERRO, nao foi possivel guardar esta licenca\n");
        return;
    }
    Licenca *atual = lista;
    while(atual != NULL){
        fwrite(atual,sizeof(Licenca),1,fp);
        atual = atual->seguinte;
    }
    fclose(fp);
}
//carrega as licencas guardadas no ficheiro binario para a lista ligada
void carregar_licenca(Licenca **lista){
    FILE *fp= fopen(FICHEIRO_LICENCAS , "rb");
    if (fp== NULL){
     return;   
    }
    Licenca temp;
    while(fread(&temp,sizeof(Licenca),1,fp)==1){
        Licenca *nova = (Licenca *)malloc(sizeof(Licenca));
        if (nova == NULL){
            printf ("ERRO: memoria insuficiente\n");
            fclose(fp);
            return;
        }
        *nova = temp;
        nova->atribuicao = NULL;
        nova->seguinte = NULL;
        if(*lista== NULL){
            *lista = nova;

        }else{
            Licenca *atual = *lista;
            while(atual->seguinte != NULL){
                atual= atual->seguinte;
            }
            atual->seguinte= nova;
        }
    }
    fclose(fp);
}
//lista todas as licencas criadas com todos os seus dados 
void listar_licencas(Licenca *lista) {

    Licenca *atual = lista;
    while(atual != NULL) {
        printf("ID: %d\n", atual->id);  
        printf("Produto: %s\n", atual->nome_produto);
printf("Fabricante: %s\n", atual->fabricante);
switch(atual->tipo) {
    case PERPETUA: printf("Tipo: Perpetua\n"); break;
    case SUBSCRICAO_ANUAL: printf("Tipo: Subscricao anual\n"); break;
    case OEM: printf("Tipo: OEM\n"); break;
    case EDUCACIONAL: printf("Tipo: Educacional\n"); break;
}
switch(atual->estado) {
    case ATIVA: printf("Estado: Ativa\n"); break;
    case EXPIRADA: printf("Estado: Expirada\n\n"); break;
    case SUSPENSA: printf("Estado: Suspensa\n\n"); break;
    case REVOGADA: printf("Estado: Revogada\n\n"); break;
}
printf("Numero de postos: %d\n", atual->num_de_postos);
printf("Postos usados: %d\n", atual->postos_usados);
printf("Valor: %f\n", atual->custo);
printf("Data de aquisecao: %d %d %d\n", atual->data_de_aq.dia, atual->data_de_aq.mes, atual->data_de_aq.ano);
printf("Data de validade: %d %d %d\n",atual->data_de_val.dia, atual->data_de_val.mes, atual->data_de_val.ano);

printf("-------------------\n");
        atual = atual->seguinte;
}       
}

//remove uma licenca da lista ligada pelo seu id 
void remover_licenca(Licenca **lista) {
    int id_a_remover;
    
    printf("ID da licenca a remover: ");
char buf[16];
fgets(buf, sizeof(buf), stdin);
sscanf(buf, "%d", &id_a_remover);
    
    Licenca *atual = *lista;
    Licenca *anterior = NULL;

    while (atual != NULL) {
        if (atual->id == id_a_remover) {
            if (anterior == NULL) {
                *lista = atual->seguinte;
            } else {
                anterior->seguinte = atual->seguinte;
            }
            free(atual);
            printf("Licenca removida!\n");
            return;
        }
        anterior = atual;
        atual = atual->seguinte;
    }
    printf("Licenca nao encontrada.\n");
}
//permite ao admin editar uma licenca 
void editar_licenca(Licenca *lista) {
    int id;
    char buf[100];
    
    if (lista == NULL) {
        printf("Nao existem licencas registadas.\n");
        return;
    }
    
    printf("ID da licenca a editar: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &id);
    
    Licenca *atual = lista;
    while (atual != NULL) {
        if (atual->id == id) {
            break;
        }
        atual = atual->seguinte;
    }
    
    if (atual == NULL) {
        printf("Licenca nao encontrada.\n");
        return;
    }
    
    int opcao;
    do {
        printf("\n=== EDITAR LICENCA (ID: %d) ===\n", atual->id);
        printf("1. Alterar Estado Atual (Atual: ", atual->id);
        switch(atual->estado) {
            case ATIVA: printf("Ativa"); break;
            case EXPIRADA: printf("Expirada"); break;
            case SUSPENSA: printf("Suspensa"); break;
            case REVOGADA: printf("Revogada"); break;
        }
        printf(")\n");
        printf("2. Alterar Numero de Postos (Atual: %d)\n", atual->num_de_postos);
        printf("3. Alterar Custo (Atual: %.2f)\n", atual->custo);
        printf("0. Voltar e Guardar\n");
        printf("Opcao: ");
        
        fgets(buf, sizeof(buf), stdin);
        sscanf(buf, "%d", &opcao);
        
        switch(opcao) {
            case 1: {
                int novo_est;
                printf("\nNovos Estados disponiveis:\n1. Ativa\n2. Expirada\n3. Suspensa\n4. Revogada\nEscolha: ");
                fgets(buf, sizeof(buf), stdin);
                sscanf(buf, "%d", &novo_est);
                if(novo_est >= 1 && novo_est <= 4) {
                    atual->estado = (EstadoLicenca)(novo_est - 1);
                    printf("Estado alterado com sucesso!\n");
                } else {
                    printf("Opcao invalida.\n");
                }
                break;
            }
            case 2: {
                int novos_postos;
                printf("Novo numero de postos: ");
                fgets(buf, sizeof(buf), stdin);
                sscanf(buf, "%d", &novos_postos);
                if (novos_postos >= atual->postos_usados) {
                    atual->num_de_postos = novos_postos;
                    printf("Numero de postos atualizado!\n");
                } else {
                    printf("ERRO: Nao pode definir menos postos do que os ja utilizados (%d)!\n", atual->postos_usados);
                }
                break;
            }
            case 3:
                printf("Novo custo: ");
                fgets(buf, sizeof(buf), stdin);
                sscanf(buf, "%f", &atual->custo);
                printf("Custo atualizado!\n");
                break;
            case 0:
                printf("Alteracoes concluidas.\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while(opcao != 0);
}
// gera um ficheiro de texto com o custo de cada licenca e o total gasto   
void relatorio_custos(Licenca *lista){
    FILE *fp= fopen("relatorio.txt", "w");

    if(fp== NULL){
        printf("ERRO ao tentar criar o ficheiro");
        return;
    }

    Licenca *atual = lista;
    float total= 0;
    while(atual!=NULL){
        fprintf(fp,"Produto: %s\n", atual->nome_produto);
        fprintf(fp, "Fabricante: %s\n", atual->fabricante);
        fprintf(fp, "Custo: %.2f\n", atual->custo);
        fprintf(fp, "-------------------\n");
        total += atual->custo;
        atual = atual->seguinte;
}
fprintf(fp, "TOTAL GASTO: %.2f\n", total);
fclose(fp);
printf("Relatorio gerado com sucesso!\n");
}

//exporta todas as licencas para um ficheiro CSV
void exportar_csv(Licenca *lista){
    FILE *fp= fopen("licencas.csv", "w");


    if (fp== NULL){
        printf("ERRO ao tentar abrir ficheiro");
        return;
    }
    fprintf(fp, "ID,Produto,Fabricante,Tipo,Estado,Postos,Postos Usados,Custo\n");
    Licenca *atual = lista;
while (atual != NULL) {
 fprintf(fp, "%d,%s,%s,%d,%d,%d,%d,%.2f\n", 
    atual->id, 
    atual->nome_produto, 
    atual->fabricante,
    atual->tipo,
    atual->estado,
    atual->num_de_postos,
    atual->postos_usados,
    atual->custo);
    atual = atual->seguinte;
}
fclose(fp);
printf("Ficheiro CSV exportado com sucesso!\n");
}

//exporta todas as licencas para um ficheiro de texto 
void exportar_txt(Licenca *lista){
    FILE *fp = fopen("exportar.txt", "w");
    if (fp == NULL) {
        printf("ERRO ao tentar abrir o ficheiro\n");
        return;
    }

    Licenca *atual = lista;
    while (atual != NULL) {
        fprintf(fp, "ID: %d\n", atual->id);
        fprintf(fp, "Produto: %s\n", atual->nome_produto);
        fprintf(fp, "Fabricante: %s\n", atual->fabricante);
        fprintf(fp, "Tipo: %d\n", atual->tipo);
        fprintf(fp, "Estado: %d\n", atual->estado);
        fprintf(fp, "Postos: %d\n", atual->num_de_postos);
        fprintf(fp, "Custo: %.2f\n", atual->custo);
        
        atual = atual->seguinte;
    }

    fclose(fp);
    printf("Ficheiro TXT exportado com sucesso!\n");
}

//verifica e alerta sobre as licencas que vao expirar nos proximos 30 dias 
void alertas_expiracao(Licenca *lista) {
    time_t agora = time(NULL);
    struct tm *hoje = localtime(&agora);
    
    int dia_hoje = hoje->tm_mday;
    int mes_hoje = hoje->tm_mon + 1;
    int ano_hoje = hoje->tm_year + 1900;
    
    printf("\t=== ALERTAS DE EXPIRACAO ===\n");
    Licenca *atual = lista;
int encontrou = 0;

while (atual != NULL) {
    if (atual->estado == ATIVA) {
        int dias_val = atual->data_de_val.ano * 365 + atual->data_de_val.mes * 30 + atual->data_de_val.dia;
        int dias_hoje = ano_hoje * 365 + mes_hoje * 30 + dia_hoje;
        
        if (dias_val - dias_hoje <= 30 && dias_val - dias_hoje >= 0) {
            encontrou = 1;
            printf("ALERTA: %s expira em %d/%d/%d\n",
                atual->nome_produto,
                atual->data_de_val.dia,
                atual->data_de_val.mes,
                atual->data_de_val.ano);
        }
    }
    atual = atual->seguinte;
}

if (encontrou == 0) {
    printf("Nenhuma licenca a expirar nos proximos 30 dias.\n");
}
    
}

//ordena as licencas da lista  pelo criterio pretendido 
void ordenar_licencas(Licenca *lista, int criterio) {
    if (lista == NULL) return;

    int trocou;
    do {
        trocou = 0;
        Licenca *atual = lista;

        while (atual != NULL && atual->seguinte != NULL) {
            int trocar = 0;

            if (criterio == 1) {
                if (strcmp(atual->nome_produto, atual->seguinte->nome_produto) > 0)
                    trocar = 1;
            } else if (criterio == 2) {
                int d1 = atual->data_de_aq.ano * 365 + atual->data_de_aq.mes * 30 + atual->data_de_aq.dia;
                int d2 = atual->seguinte->data_de_aq.ano * 365 + atual->seguinte->data_de_aq.mes * 30 + atual->seguinte->data_de_aq.dia;
                if (d1 > d2) trocar = 1;
            } else if (criterio == 3) {
                int d1 = atual->data_de_val.ano * 365 + atual->data_de_val.mes * 30 + atual->data_de_val.dia;
                int d2 = atual->seguinte->data_de_val.ano * 365 + atual->seguinte->data_de_val.mes * 30 + atual->seguinte->data_de_val.dia;
                if (d1 > d2) trocar = 1;
            }
if (trocar) {
    
    Licenca temp = *atual;
    
    atual->id = atual->seguinte->id;
    strncpy(atual->nome_produto, atual->seguinte->nome_produto, sizeof(atual->nome_produto));
    strncpy(atual->fabricante, atual->seguinte->fabricante, sizeof(atual->fabricante));
    atual->tipo = atual->seguinte->tipo;
    strncpy(atual->chave_atri, atual->seguinte->chave_atri, sizeof(atual->chave_atri));
    atual->num_de_postos = atual->seguinte->num_de_postos;
    atual->postos_usados = atual->seguinte->postos_usados;
    atual->data_de_aq = atual->seguinte->data_de_aq;
    atual->data_de_val = atual->seguinte->data_de_val;
    atual->custo = atual->seguinte->custo;
    atual->estado = atual->seguinte->estado;

    atual->seguinte->id = temp.id;
    strncpy(atual->seguinte->nome_produto, temp.nome_produto, sizeof(temp.nome_produto));
    strncpy(atual->seguinte->fabricante, temp.fabricante, sizeof(temp.fabricante));
    atual->seguinte->tipo = temp.tipo;
    strncpy(atual->seguinte->chave_atri, temp.chave_atri, sizeof(temp.chave_atri));
    atual->seguinte->num_de_postos = temp.num_de_postos;
    atual->seguinte->postos_usados = temp.postos_usados;
    atual->seguinte->data_de_aq = temp.data_de_aq;
    atual->seguinte->data_de_val = temp.data_de_val;
    atual->seguinte->custo = temp.custo;
    atual->seguinte->estado = temp.estado;

    trocou = 1;
}

            atual = atual->seguinte;
        }
    } while (trocou);
}

//gera um ficheiro de texto com a utilizacao de postos de cada licenca
void relatorio_utilizacao(Licenca *lista){

    FILE *fp= fopen("relatorio_utilizacao.txt", "w");

    if(fp==NULL){
        printf("ERRO ao tentar abrir o ficheiro\n");
        return;
    }
    Licenca *atual = lista ;

    while (atual!= NULL){
        fprintf(fp,"Produto: %s\n", atual->nome_produto);
        fprintf(fp,"Postos totais : %d\n", atual->num_de_postos);
        fprintf(fp, "Postos usados: %d\n", atual->postos_usados);
        fprintf(fp, "Postos livres: %d\n", atual->num_de_postos - atual->postos_usados);
        atual = atual->seguinte;
    }
fclose(fp);
printf("Relatorio gerado com sucesso\n");
}
//mostra o numero de licencas ativas, postos livres e custo total 
void estatisticas_licencas(Licenca *lista ){
    int contador = 0, posto_totais=0;
    float custos=0;
    Licenca *atual=lista;
    while(atual!=NULL){
        if (atual->estado == ATIVA){
            contador++;
        }
        posto_totais += atual->num_de_postos - atual->postos_usados;
        custos += atual->custo;
        atual = atual->seguinte;
    }
    printf("Licencas Ativas : %d\n", contador );
    printf("Postos livres : %d\n",posto_totais);
    printf("Custo total : %.2f\n", custos);

}
//liberta memoria de todas  as licencas  e as suas atribuicoes da lista ligada
void libertar_licencas(Licenca *lista) {
    Licenca *atual = lista;
    while (atual != NULL) {
        Atribuicao *a = atual->atribuicao;
        while (a != NULL) {
            Atribuicao *prox = a->seguinte;
            free(a);
            a = prox;
        }
        Licenca *prox = atual->seguinte;
        free(atual);
        atual = prox;
    }
}

