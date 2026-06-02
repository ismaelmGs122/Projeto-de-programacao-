#ifndef ATRIBUICOES_H
#define ATRIBUICOES_H

#include "structs.h"

#define FICHEIRO_ATRIB "atribuicoes.dat"

void carregar_atribuicoes(Licenca *lista);
void guardar_atribuicoes(Licenca *lista);

void registar_atribuicao(Licenca *lista, int *next_id_atr);
void listar_atribuicoes(Licenca *lic);
void remover_atribuicao(Licenca *lista);
void consultar_licencas_atribuidas(User *gestor, Licenca *lista);
void consultar_historico_licenca(Licenca *lista);

#endif
