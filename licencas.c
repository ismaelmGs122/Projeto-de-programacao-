#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "licencas.h"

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





