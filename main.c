#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "users.h"
#include "licencas.h"   


void criar_admin_default(User **lista, int *next_id) {
    User *novo = (User *)malloc(sizeof(User));
    if (novo == NULL) return;
 
    novo->id= (*next_id)++;
    novo->perfil= ADMIN;
    novo->ativo= 1;
    novo->primeiro_login = 1;   
    novo->seguinte= NULL;
 
    strncpy(novo->username, "admin", sizeof(novo->username) - 1);
    strncpy(novo->password, "admin", sizeof(novo->password) - 1);
    strncpy(novo->nome,"Administrador", sizeof(novo->nome) - 1);
    strncpy(novo->email,"",sizeof(novo->email)    - 1);
 
    *lista = novo;
 
    guardar_users(*lista);
    printf("Utilizador admin criado com password padrao: admin\n");
}
 
 
    void menu_admin(Licenca **lista_licencas, int *next_id_licenca,User *lista_users) {
        int opcao;
        do {
            printf("\n=== MENU ADMINISTRADOR ===\n");
            printf("1. Gerir licencas\n");
            printf("2. Gerir utilizadores\n");
            printf("3. Relatorios\n");
            printf("0. Sair\n");
            printf("Opcao: ");
            char buf[16];
            fgets(buf, sizeof(buf), stdin);
            sscanf(buf, "%d", &opcao);

            switch (opcao) {
                case 1: {
                    int op;
                    do {
                        printf("\n=== GERIR LICENCAS ===\n");
                        printf("1. Adicionar licenca\n");
                        printf("2. Listar licencas\n");
                        printf("3. Remover licenca\n");
                        printf("4. Editar licenca\n");
                        printf("5. Registar instalacao\n");
                        printf("6. Remover instalacao\n");
                        printf("7. Listar instalacoes de uma licenca\n");
                        printf("0. Voltar\n");
                        printf("Opcao: ");
                        char buf[16];
                        fgets(buf, sizeof(buf), stdin);
                        sscanf(buf, "%d", &op);
                        switch(op) {
                            case 1: adicionar_licenca(lista_licencas, next_id_licenca);guardar_licenca(*lista_licencas); break;
                            case 2: listar_licencas(*lista_licencas); break;
                            case 3: remover_licenca(lista_licencas); guardar_licenca(*lista_licencas); break;
                            case 4: editar_licenca(*lista_licencas); guardar_licenca(*lista_licencas); break;
                            case 0: break;
                            default: printf("Opcao invalida\n");
                        }
                    } while(op != 0);
                    break;
                }
                case 2: validar_gestores(lista_users); guardar_users(lista_users); break;
                case 3: printf("(em desenvolvimento)\n"); break;
                case 0: printf("A sair...\n"); break;
                default: printf("Opcao invalida.\n");
            }
        } while (opcao != 0);
    }
    
 
void menu_gestor() {
    int opcao;
    do {
        printf("\n=== MENU GESTOR ===\n");
        printf("1. Consultar licencas\n");
        printf("2. Registar instalacao\n");
        printf("3. Solicitar renovacao\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        char buf[16];
        getchar();
        fgets(buf, sizeof(buf), stdin);
        sscanf(buf, "%d", &opcao);
 
        switch (opcao) {
            case 1: printf("(em desenvolvimento)\n"); break;
            case 2: printf("(em desenvolvimento)\n"); break;
            case 3: printf("(em desenvolvimento)\n"); break;
            case 0: printf("A sair...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}
 
 
int main() {
    User *lista_users = NULL;
    int   next_id     = 1;

    Licenca *lista_licencas = NULL;
int next_id_licenca = 1;
    
    carregar_users(&lista_users);
    carregar_licenca(&lista_licencas);
    
Licenca *l = lista_licencas; 
while (l != NULL) {
    if (l->id >= next_id_licenca) next_id_licenca = l->id + 1;
    l = l->seguinte;
}

    
    if (lista_users == NULL) {
        criar_admin_default(&lista_users, &next_id);
    }
 
    int a_correr = 1;
    while (a_correr) {
        printf("\n=== SISTEMA DE GESTAO DE LICENCAS ===\n");
        printf("1. Login\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        int opcao;
        char buf[16];
        fgets(buf, sizeof(buf), stdin);
        sscanf(buf, "%d", &opcao);
 
        switch (opcao) {
            case 1: {
                User *user = fazer_login(lista_users);
 
                if (user == NULL) {
                    printf("Utilizador nao encontrado.\n");
                    printf("Deseja registar-se? (1-Sim / 0-Nao): ");
                    int resp;
                    char buf2[16];
                    fgets(buf2, sizeof(buf2), stdin);
                    sscanf(buf2, "%d", &resp);
                    if (resp == 1) {
                        registar_user(&lista_users, &next_id);
                        guardar_users(lista_users);
                    }
                } else {
                    
                    printf("Bem-vindo, %s!\n", user->nome);
 
                    if (user->primeiro_login == 1) {
                        printf("Por seguranca, deve alterar a sua password.\n");
                        mudar_password(user, &lista_users);
                    }
 
                    if (user->perfil == ADMIN) {
                        menu_admin(&lista_licencas, &next_id_licenca,lista_users);
                    } else {
                        menu_gestor();
                    }
                }
                break;
            }
            case 0:
                a_correr = 0;
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }
 
    libertar_users(lista_users);
 
    printf("Programa terminado.\n");
    return 0;
}
 



