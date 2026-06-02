#ifndef RENOVACOES_H
#define RENOVACOES_H
#include "structs.h"
#define FICHEIRO_RENOVACOES "renovacoes.dat"

void solicitar_renovacao(Licenca *lista, User *gestor, PedidoRenovacao **pedidos, int *next_id);
void guardar_pedidos(PedidoRenovacao *lista);
void carregar_pedidos(PedidoRenovacao **lista);
void aprovar_renovacoes(PedidoRenovacao *pedidos, Licenca *licencas);
void libertar_pedidos(PedidoRenovacao *lista);


#endif