#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "atribuicoes.h"
#include "structs.h"

void carregar_atribuicoes(Licenca *lista) {
    FILE *fp = fopen(FICHEIRO_ATRIB, "rb");
    if (!fp) return;

    Atribuicao temp;

    while (fread(&temp, sizeof(Atribuicao), 1, fp) == 1) {
        Licenca *lic = lista;

        while (lic != NULL) {
            if (lic->id == temp.id_licenca) {
                Atribuicao *nova = malloc(sizeof(Atribuicao));
                *nova = temp;
                nova->seguinte = NULL;

                if (lic->atribuicao == NULL) {
                    lic->atribuicao = nova;
                } else {
                    Atribuicao *a = lic->atribuicao;
                    while (a->seguinte != NULL) a = a->seguinte;
                    a->seguinte = nova;
                }
                break;
            }
            lic = lic->seguinte;
        }
    }

    fclose(fp);
}

void guardar_atribuicoes(Licenca *lista) {
    FILE *fp = fopen(FICHEIRO_ATRIB, "wb");
    if (!fp) return;

    Licenca *lic = lista;
    while (lic != NULL) {
        Atribuicao *a = lic->atribuicao;
        while (a != NULL) {
            fwrite(a, sizeof(Atribuicao), 1, fp);
            a = a->seguinte;
        }
        lic = lic->seguinte;
    }

    fclose(fp);
}

void registar_atribuicao(Licenca *lista, int *next_id_atr) {
    int id_lic;
    char buf[100];

    printf("ID da licença a atribuir: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &id_lic);

    Licenca *lic = lista;
    while (lic != NULL && lic->id != id_lic)
        lic = lic->seguinte;

    if (!lic) {
        printf("Licença não encontrada.\n");
        return;
    }

    if (lic->postos_usados >= lic->num_de_postos) {
        printf("ERRO: Não há postos disponíveis.\n");
        return;
    }

    Atribuicao *nova = malloc(sizeof(Atribuicao));
    nova->id = (*next_id_atr)++;
    nova->id_licenca = id_lic;

    printf("ID do posto/máquina: ");
    fgets(nova->id_posto, sizeof(nova->id_posto), stdin);
    nova->id_posto[strcspn(nova->id_posto, "\n")] = '\0';

    printf("Responsável: ");
    fgets(nova->responsavel, sizeof(nova->responsavel), stdin);
    nova->responsavel[strcspn(nova->responsavel, "\n")] = '\0';

    printf("Data de instalação (dia mes ano): ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d %d %d", &nova->data_aquisicao.dia,
                            &nova->data_aquisicao.mes,
                            &nova->data_aquisicao.ano);

    nova->ativa = 1;
    nova->seguinte = NULL;

    if (lic->atribuicao == NULL) {
        lic->atribuicao = nova;
    } else {
        Atribuicao *a = lic->atribuicao;
        while (a->seguinte != NULL) a = a->seguinte;
        a->seguinte = nova;
    }

    lic->postos_usados++;

    guardar_atribuicoes(lista);

    printf("Instalação registada com sucesso!\n");
}

void listar_atribuicoes(Licenca *lic) {
    if (!lic || !lic->atribuicao) {
        printf("Sem atribuições.\n");
        return;
    }

    Atribuicao *a = lic->atribuicao;

    while (a != NULL) {
        printf("ID atribuição: %d\n", a->id);
        printf("Posto: %s\n", a->id_posto);
        printf("Responsável: %s\n", a->responsavel);
        printf("Data: %02d-%02d-%04d\n",
               a->data_aquisicao.dia,
               a->data_aquisicao.mes,
               a->data_aquisicao.ano);
        printf("Estado: %s\n", a->ativa ? "Ativa" : "Desinstalada");
        printf("-------------------------\n");
        a = a->seguinte;
    }
}

void remover_atribuicao(Licenca *lista) {
    int id_atr;
    char buf[50];

    printf("ID da atribuição a remover: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &id_atr);

    Licenca *lic = lista;

    while (lic != NULL) {
        Atribuicao *a = lic->atribuicao;
        Atribuicao *ant = NULL;

        while (a != NULL) {
            if (a->id == id_atr) {
                a->ativa = 0;
                lic->postos_usados--;
                guardar_atribuicoes(lista);
                printf("Atribuição desinstalada.\n");
                return;
            }
            ant = a;
            a = a->seguinte;
        }

        lic = lic->seguinte;
    }

    printf("Atribuição não encontrada.\n");
}


void consultar_licencas_atribuidas(User *gestor, Licenca *lista) {
Licenca *lic = lista;
while (lic != NULL) {
    Atribuicao *a = lic->atribuicao;
while (a != NULL) {
    if (a->ativa == 1) {
    printf("ID atribuição: %d\n", a->id);
        printf("Posto: %s\n", a->id_posto);
        printf("Responsável: %s\n", a->responsavel);
        printf("Data: %02d-%02d-%04d\n",
               a->data_aquisicao.dia,
               a->data_aquisicao.mes,
               a->data_aquisicao.ano);
    
}
    a = a->seguinte;
}
lic = lic->seguinte;
}
}

void consultar_historico_licenca(Licenca *lista){
    int id;
    char buf[50];
    printf("ID da licenca: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &id);

    Licenca *lic = lista ;
    while (lic != NULL){
        if(lic->id == id ){
        listar_atribuicoes(lic);
        return;
    }
    lic = lic->seguinte;
}
printf("licenca nao encontrada \n");
}