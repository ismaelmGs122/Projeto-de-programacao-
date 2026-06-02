#ifndef LICENCAS_H 
#define LICENCAS_H 
#include "structs.h" 
#define FICHEIRO_LICENCAS "licencas.dat"

void adicionar_licenca(Licenca **lista, int *next_id);
void guardar_licenca(Licenca *lista);
void carregar_licenca(Licenca **lista);
void listar_licencas(Licenca *lista);
void remover_licenca(Licenca **lista);
void editar_licenca(Licenca *lista);    


#endif