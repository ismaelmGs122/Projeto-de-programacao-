#ifndef LICENCAS_H 
#define LICENCAS_H 
#include "structs.h" 
#define FICHEIRO_LICENCAS "licencas.dat"
//
void adicionar_licenca(Licenca **lista, int *next_id);
void guardar_licenca(Licenca *lista);
void carregar_licenca(Licenca **lista);
void listar_licencas(Licenca *lista);
void remover_licenca(Licenca **lista);
void editar_licenca(Licenca *lista);    
void relatorio_custos(Licenca *lista);
void exportar_csv(Licenca *lista); 
void exportar_txt(Licenca *lista);
void alertas_expiracao(Licenca *lista);
void ordenar_licencas(Licenca *lista, int criterio);
void relatorio_utilizacao(Licenca *lista);
void estatisticas_licencas(Licenca *lista);
void libertar_licencas(Licenca *lista);

#endif