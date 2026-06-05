#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "users.h"
#include "licencas.h"
#include "atribuicoes.h"  
#include "renovacoes.h" 

//cria o utilizador admin ja com username e password predefinida "admin"
void criar_admin_default(User **lista, int *next_id) {
    User *novo = (User *)malloc(sizeof(User));
    if (novo == NULL) return;

    novo->id = (*next_id)++;
    novo->perfil = ADMIN;
    novo->ativo = 1;
    novo->primeiro_login = 1;
    novo->seguinte = NULL;

    strncpy(novo->username, "admin", sizeof(novo->username) - 1);
    strncpy(novo->password, "admin", sizeof(novo->password) - 1);
    strncpy(novo->nome, "Administrador", sizeof(novo->nome) - 1);
    strncpy(novo->email, "", sizeof(novo->email) - 1);

    *lista = novo;

    guardar_users(*lista);
    printf("Utilizador admin criado com password padrao: admin\n");
}

//apresenta o menu do administrador e permite aceder a todas as funcionalidades do sistema
void menu_admin(Licenca **lista_licencas, int *next_id_licenca, User *lista_users, int *next_id_atr,PedidoRenovacao **pedidos, int *next_id_pedido) {
    int opcao;
    do {
        printf("\n=== MENU ADMINISTRADOR ===\n");
        printf("1. Gerir licencas\n");
        printf("2. Gerir utilizadores\n");
        printf("3. Relatorios\n");
        printf("4. Exportar CSV\n");
        printf("5. Exportar TXT\n");
        printf("6. Alertas de expiracao\n");
        printf("7. Ordenar licencas\n");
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

                    fgets(buf, sizeof(buf), stdin);
                    sscanf(buf, "%d", &op);

                    switch (op) {

                        case 1:
                            adicionar_licenca(lista_licencas, next_id_licenca);
                            guardar_licenca(*lista_licencas);
                            break;

                        case 2:
                            listar_licencas(*lista_licencas);
                            break;

                        case 3:
                            remover_licenca(lista_licencas);
                            guardar_licenca(*lista_licencas);
                            break;

                        case 4:
                            editar_licenca(*lista_licencas);
                            guardar_licenca(*lista_licencas);
                            break;

                        case 5:
                            registar_atribuicao(*lista_licencas, next_id_atr);
                            guardar_atribuicoes(*lista_licencas);
                            break;

                        case 6:
                            remover_atribuicao(*lista_licencas);
                            guardar_atribuicoes(*lista_licencas);
                            break;

                        case 7: {
                            int id;
                            printf("ID da licenca: ");
                            fgets(buf, sizeof(buf), stdin);
                            sscanf(buf, "%d", &id);

                            Licenca *l = *lista_licencas;
                            while (l != NULL && l->id != id)
                                l = l->seguinte;

                            if (l == NULL)
                                printf("Licenca nao encontrada.\n");
                            else
                                listar_atribuicoes(l);

                            break;
                        }

                        case 0:
                            break;

                        default:
                            printf("Opcao invalida\n");
                    }

                } while (op != 0);
                break;
            }

            case 2:
                validar_gestores(lista_users);
                guardar_users(lista_users);
                aprovar_renovacoes(*pedidos, *lista_licencas);
                guardar_pedidos(*pedidos);
                break;
            case 3: {
            int op;
            do {
                printf("\n=== RELATORIOS ===\n");
                printf("1. Relatorio de custos\n");
                printf("2. Relatorio de utilizacao\n");
                printf("0. Voltar\n");
                printf("Opcao: ");
                fgets(buf, sizeof(buf), stdin);
                sscanf(buf, "%d", &op);
                switch (op) {
                    case 1: relatorio_custos(*lista_licencas); break;
                    case 2: relatorio_utilizacao(*lista_licencas); break;
                    case 0: break;
                    default: printf("Opcao invalida\n");
                }
            } while (op != 0);
            break;
        }
            case 4:
                exportar_csv(*lista_licencas);
                break;

            case 5:
                exportar_txt(*lista_licencas);
                break;
            case 6:
                alertas_expiracao(*lista_licencas);
                break;
            case 7: {
                int criterio;
                printf("Ordenar por:\n");
                printf("1. Produto\n");
                printf("2. Data de aquisicao\n");
                printf("3. Data de validade\n");
                printf("Opcao: ");
                fgets(buf, sizeof(buf), stdin);
                sscanf(buf, "%d", &criterio);
                ordenar_licencas(*lista_licencas, criterio);
                printf("Licencas ordenadas!\n");
                break;
}

            case 0:
                printf("A sair...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}

// apresenta o menu do gestor e permite aceder as funcionalidades disponiveis para o seu perfil
void menu_gestor(User *gestor, Licenca *lista_licencas, int *next_id_atr,PedidoRenovacao **pedidos, int *next_id_pedido) {
    int opcao = -1;
    char buf[32];

    do {
        
        printf("\t=== MENU DO GESTOR ===\n (%s)\n", gestor->nome);
      
        printf(" 1. Ver licenças atribuídas\n");
        printf(" 2. Registar nova instalação\n");
        printf(" 3. Registar desinstalação\n");
        printf(" 4. Consultar histórico de uma licença\n");
        printf(" 5. Ver estatísticas gerais\n");
        printf(" 6. Solicitar renovacao de licenca\n");
        printf(" 0. Sair\n");
        printf(" Escolha uma opção: ");

        fgets(buf, sizeof(buf), stdin);
        sscanf(buf, "%d", &opcao);

        switch (opcao) {

            case 1:
    consultar_licencas_atribuidas(gestor, lista_licencas);
    break;

            case 2:
                printf("\n--- REGISTAR INSTALAÇÃO ---\n");
                registar_atribuicao(lista_licencas, next_id_atr);
                guardar_atribuicoes(lista_licencas);
                break;

            case 3:
                printf("\n--- REGISTAR DESINSTALAÇÃO ---\n");
                remover_atribuicao(lista_licencas);
                guardar_atribuicoes(lista_licencas);
                break;

            case 4:
                consultar_historico_licenca(lista_licencas);
                break;
            case 5:
                estatisticas_licencas(lista_licencas);
                break;
            case 6:
                solicitar_renovacao(lista_licencas, gestor, pedidos, next_id_pedido);
                guardar_pedidos(*pedidos);
                break;

            case 0:
                printf("\nA sair do menu do gestor...\n");
                break;

            default:
                printf("\nOpção inválida. Tente novamente.\n");
        }

    } while (opcao != 0);
    }


// funcao principal - inicializa o sistema, carrega os dados e arranca o programa
int main() {
        User *lista_users = NULL;
        int next_id = 1;

        Licenca *lista_licencas = NULL;
    int next_id_licenca = 1;

    int next_id_atr = 1;  

    PedidoRenovacao *lista_pedidos = NULL;  
    int next_id_pedido = 1;  

    carregar_users(&lista_users);
    carregar_licenca(&lista_licencas);
    carregar_atribuicoes(lista_licencas);
    carregar_pedidos(&lista_pedidos);

    Licenca *l = lista_licencas;
    while (l != NULL) {
        if (l->id >= next_id_licenca)
            next_id_licenca = l->id + 1;
        l = l->seguinte;
    }

    l = lista_licencas;
    while (l != NULL) {
        Atribuicao *a = l->atribuicao;
        while (a != NULL) {
            if (a->id >= next_id_atr)
                next_id_atr = a->id + 1;
            a = a->seguinte;
        }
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
                }

                else {
                    printf("Bem-vindo, %s!\n", user->nome);

                    if (user->primeiro_login == 1) {
                        printf("Por seguranca, deve alterar a sua password.\n");
                        mudar_password(user, &lista_users);
                    }

                    if (user->perfil == ADMIN)
                        menu_admin(&lista_licencas, &next_id_licenca, lista_users, &next_id_atr,&lista_pedidos, &next_id_pedido);
                    else
                        menu_gestor(user, lista_licencas, &next_id_atr,&lista_pedidos, &next_id_pedido);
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
    libertar_licencas(lista_licencas);
    libertar_pedidos(lista_pedidos);
    printf("Programa terminado.\n");
    return 0;
}

 



