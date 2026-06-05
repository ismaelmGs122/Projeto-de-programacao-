#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "renovacoes.h"
//permite ao gestor solicitar a renovacao  de uma licenca ao administrador 
void solicitar_renovacao(Licenca *lista, User *gestor, PedidoRenovacao **pedidos, int *next_id) {
    int id;
    char buf[50];

    printf("ID da licenca a renovar: ");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &id);

    Licenca *lic = lista;
    while (lic != NULL) {
        if (lic->id == id) break;
        lic = lic->seguinte;
    }

    if (lic == NULL) {
        printf("Licenca nao encontrada.\n");
        return;
    }

    PedidoRenovacao *novo = malloc(sizeof(PedidoRenovacao));
    if (novo == NULL) {
        printf("ERRO: memoria insuficiente\n");
        return;
    }

    novo->id = (*next_id)++;
    novo->id_licenca = id;
    strncpy(novo->gestor, gestor->username, sizeof(novo->gestor) - 1);
    novo->aprovado = -1;
    novo->seguinte = NULL;

    if (*pedidos == NULL) {
        *pedidos = novo;
    } else {
        PedidoRenovacao *atual = *pedidos;
        while (atual->seguinte != NULL) atual = atual->seguinte;
        atual->seguinte = novo;
    }

    printf("Pedido de renovacao enviado!\n");
}
// guarda todos os pedidos de renovacao no ficheiro binario
void guardar_pedidos(PedidoRenovacao *lista) {
    FILE *fp = fopen(FICHEIRO_RENOVACOES, "wb");
    if (fp == NULL){
        printf("ERRO nao foi possivel guardar este pedido\n");
        return;
    }

    PedidoRenovacao *atual = lista;  
    while(atual != NULL){ 
            fwrite(atual,sizeof(PedidoRenovacao),1,fp);
            atual = atual->seguinte;
        }
        fclose(fp);
}


// carrega os pedidos de renovacao guardados no ficheiro binario para a lista ligada
void carregar_pedidos(PedidoRenovacao **lista) {
    FILE *fp= fopen(FICHEIRO_RENOVACOES, "rb");

    if (fp==NULL){
        printf("ERRO nao foi possivel guardar este pedido \n");
        return;
    }

    PedidoRenovacao temp;
    while(fread(&temp,sizeof(PedidoRenovacao),1 ,fp)==1){
        PedidoRenovacao *novo  = (PedidoRenovacao *)malloc(sizeof(PedidoRenovacao));
        if (novo == NULL){
            printf ("ERRO: memoria insuficiente\n");
            fclose(fp);
            return;
        }
        *novo = temp;
        novo->seguinte = NULL;
        if(*lista== NULL){
            *lista = novo;

        }else{
            PedidoRenovacao *atual = *lista;
            while(atual->seguinte != NULL){
                atual= atual->seguinte;
            }
            atual->seguinte= novo;
        }
    }
    fclose(fp);
}
//mostra os pedidos de renovacao pendentes e permiteo ao admin para aprovar ou recusar 
void aprovar_renovacoes(PedidoRenovacao *pedidos, Licenca *licencas) {

    PedidoRenovacao *atual = pedidos;
    Licenca *lic = licencas;

    while(atual != NULL){
        if(atual->aprovado == -1){
            printf("ID pedido: %d\n", atual->id);
            printf("ID licenca: %d\n", atual->id_licenca);
            printf("Gestor: %s\n", atual->gestor);
            printf("Aprovar? (1-Sim / 0-Nao): ");
             int resp;
            char buf[16];
            fgets(buf, sizeof(buf), stdin);
            sscanf(buf, "%d", &resp);
            if (resp == 1) {
                atual->aprovado = 1;
                printf("Pedido aprovado!\n");
            } else {
                atual->aprovado = 0;
                printf("Pedido recusado.\n");
            }
        }
        atual = atual->seguinte;
    }
}

//liberta memoria  de todos  os pedidos da renovacao da lista ligada 
void libertar_pedidos(PedidoRenovacao *lista) {
    PedidoRenovacao *atual = lista;
    while (atual != NULL) {
        PedidoRenovacao *prox = atual->seguinte;
        free(atual);
        atual = prox;
    }
}



    
