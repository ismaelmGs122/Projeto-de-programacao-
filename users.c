#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "users.h"

//carrega os utilizadore guardados no ficheiro binario para  a lista ligada
void carregar_users(User **lista){
    FILE *fp= fopen(FICHEIRO_USERS , "rb");
    if (fp== NULL){
     return;   
    }
    User temp;
    while(fread(&temp,sizeof(User),1,fp)==1){
        User *novo = (User *)malloc(sizeof(User));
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
            User *atual = *lista;
            while(atual->seguinte != NULL){
                atual= atual->seguinte;
            }
            atual->seguinte= novo;
        }
    }
    fclose(fp);
}

//guarda os utilizadores guardados no ficheiro binario para a lista ligada
void guardar_users(User *lista){
    FILE *fp=fopen(FICHEIRO_USERS,"wb");
    if(fp==NULL){
        printf("ERRO, nao foi possivel guardar este utilizador\n");
        return;
    }
    User *atual = lista;
    while(atual != NULL){
        fwrite(atual,sizeof(User),1,fp);
        atual = atual->seguinte;
    }
    fclose(fp);
}
 
//cria um novo utilizador, preenche os seus dados e adiciona-o a lista ligada
User *criar_user(User **lista, int *next_id, char *username, char *password, char *nome, char *email, Perfil perfil, int ativo){
    
    User *novo = (User *)malloc(sizeof(User));
    if(novo == NULL){
        printf("ERRO, memoria insuficiente\n");
        return NULL;
    }

    novo->id=(*next_id)++;
    novo->perfil=perfil;
    novo->ativo= ativo;
    novo-> primeiro_login=0;
    novo->seguinte=NULL;
    
    
    strncpy(novo->username,username,sizeof(novo->username)- 1);
    strncpy(novo->password,password,sizeof(novo->password)-1);
    strncpy(novo->nome,nome,sizeof(novo->nome)-1);
    strncpy(novo->email,email,sizeof(novo->email) -1);

    if(*lista ==NULL){
        *lista =novo;
    }else{
        User *atual=*lista;
        while(atual->seguinte != NULL){
            atual  = atual -> seguinte ;
        }
        atual->seguinte=novo;
         
    }
   return novo;
}
//vai correr a lista ligada e procurar um utilizador especifico  
    User *procurar_user(User *lista, char *username){   
        User *atual  = lista ;
        while(atual != NULL){
            if(strcmp(atual->username , username)==0){
                return atual;
            }
            atual = atual->seguinte;
        }
        return NULL;
    }




//pergunta ao utilizador os seus dados para este poder fazer login 
    User *fazer_login(User *lista){
            char username[100];
            char password[100];


            printf("\t=LOGIN=\t\n");
            printf("Username:\n");
            char buf[100];
            fgets(buf, sizeof(buf), stdin);
            buf[strcspn(buf, "\n")] = '\0';
            strncpy(username, buf, sizeof(username) - 1);

            printf("Password:\n");
            fgets(buf, sizeof(buf), stdin);
            buf[strcspn(buf, "\n")] = '\0';
            strncpy(password, buf, sizeof(password) - 1);

            User *user = procurar_user(lista, username);

            if(user==NULL){
                return NULL;
            }

            if(strcmp(user->password, password)!= 0){
                printf("password INCORRETA.\n");
                return NULL;
            }

            if(user->ativo == 0){
                printf("A sua conta ainda nao foi ativa \n");
                return NULL;
            }
            return user;
    }



// pede os dados do utilizador e cria uma nova conta  de gestor  pendente de validacao 
    void registar_user(User **lista, int *next_id){
        char username[100];
        char password[100];
        char nome[100];
        char email[100];


        printf("\n\t==REGISTO==\n");
        printf("Username:\n");
        scanf("%99s", username);

        if(procurar_user(*lista,username) != NULL){
            printf("Esse username já existe.Coloque outro");
            return;
        }
        printf("Password:\n");
        scanf("%99s",password);

        printf("Nome completo:\n");
        getchar();
        scanf("%99[^\n]", nome);

        printf("Introduza o seu email : \n");
        scanf("%99s",email);

        criar_user(lista, next_id,username,password, nome, email, GESTOR, 0);

        printf("Registo concluido! Espere que o administrador valide a sua conta");
        return;
    }

    //permite ao utilizador mudar a password 
    void mudar_password(User *utilizador, User **lista){
        char nova[50];
        char confirmar[50];


        printf("\t==ALTERAR_PASSWORD==");
        printf("Nova password:\n");
        scanf("%49s",nova);

        printf("\t==CONFIRME_A_PASSWORD==");
        scanf("%49s",confirmar);


        if(strcmp(nova,confirmar) != 0){
            printf("As password nao coincidem");
            mudar_password(utilizador,lista);
            return;
        }

        strncpy(utilizador->password,nova,sizeof(utilizador->password));

        utilizador->primeiro_login = 0;
        guardar_users(*lista);

        printf("Password alterada com sucesso");
        return;
    }

// liberta memoria de todos os utilizadores da lista ligada 
    void libertar_users(User *lista){
        User *atual = lista;

        while(atual!= NULL){
            User *proximo = atual->seguinte;

            free(atual);
            atual=proximo;
        }
    }

// mostra ao admin os utilizadores pendentes de validacao que lhe vai permitir ativar as contas dos gestores 
void validar_gestores(User *lista) {
    User *atual = lista;
    int encontrou = 0;

    while (atual != NULL) {
        if (atual->perfil == GESTOR && atual->ativo == 0) {
            encontrou = 1;
            printf("ID: %d | Username: %s | Nome: %s\n", atual->id, atual->username, atual->nome);
            printf("Ativar esta conta? (1-Sim / 0-Nao): ");
            int resp;
            scanf("%d", &resp);
            if (resp == 1) {
                atual->ativo = 1;
                printf("Conta ativada!\n");
            }
        }
        atual = atual->seguinte;
    }

    if (encontrou == 0) {
        printf("Nao ha gestores pendentes.\n");
    }
}

