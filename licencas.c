#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "licencas.h"

void adicionar_licenca(Licenca **lista, int *next_id) {
    char nome_produto[100];
    char fabricante[100];
    char chave_atri[100];
    int opcao;
    float custo;

    Licenca *nova = (Licenca *)malloc(sizeof(Licenca));
    if (nova == NULL) {
        printf("ERRO: memoria insuficiente\n");
        return;
    }

    nova->id = (*next_id)++;
    nova->postos_usados = 0;
    nova->estado = ATIVA;
    nova->atribuicao = NULL;
    nova->seguinte = NULL;

    printf("Nome do produto: ");
    scanf("%99s", nome_produto);
    strncpy(nova->nome_produto, nome_produto, sizeof(nova->nome_produto) - 1);

    printf("Fabricante: ");
    scanf("%99s", fabricante);
    strncpy(nova->fabricante, fabricante, sizeof(nova->fabricante) - 1);

    printf("Tipo de licenca:\n");
    printf("1. Perpetua\n");
    printf("2. Subscricao anual\n");
    printf("3. OEM\n");
    printf("4. Educacional\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    switch (opcao) {
        case 1: nova->tipo = PERPETUA; break;
        case 2: nova->tipo = SUBSCRICAO_ANUAL; break;
        case 3: nova->tipo = OEM; break;
        case 4: nova->tipo = EDUCACIONAL; break;
        default: printf("Opcao invalida\n"); break;
    }

    printf("Chave atribuida: ");
    scanf("%99s", chave_atri);
    strncpy(nova->chave_atri, chave_atri, sizeof(nova->chave_atri) - 1);

    printf("Numero de postos: ");
    scanf("%d", &nova->num_de_postos);

    printf("Data de aquisicao:\n");
    printf("Dia: ");
    scanf("%d", &nova->data_de_aq.dia);
    printf("Mes: ");
    scanf("%d", &nova->data_de_aq.mes);
    printf("Ano: ");
    scanf("%d", &nova->data_de_aq.ano);

    printf("Data de validade:\n");
    printf("Dia: ");
    scanf("%d", &nova->data_de_val.dia);
    printf("Mes: ");
    scanf("%d", &nova->data_de_val.mes);
    printf("Ano: ");
    scanf("%d", &nova->data_de_val.ano);

    printf("Valor :\n");
    scanf("%f", &nova->custo);

    if(*lista == NULL){
    *lista = nova;
} else {
    Licenca *atual = *lista;
    while(atual->seguinte != NULL){
        atual = atual->seguinte;
    }
    atual->seguinte = nova;
}
    
}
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

void listar_licencas(Licenca *lista) {

    Licenca *atual = lista;
    while(atual != NULL) {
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

