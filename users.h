#ifndef USERS_H
#define USERS_H
#include "structs.h"
#define FICHEIRO_USERS "users.dat"
 

void carregar_users(User **lista);
 
void guardar_users(User *lista);
 
User *criar_user(User **lista, int *next_id, char *username, char *password, char *nome, char *email, Perfil perfil, int ativo);
 
User *procurar_user(User *lista, char *username);
 
User *fazer_login(User *lista);
 
void registar_user(User **lista, int *next_id);
 
void mudar_password(User *utilizador, User **lista);
 
void libertar_users(User *lista);

void validar_gestores(User *lista);
 
#endif
