#ifndef STRUCTS_H
#define STRUCTS_H



// 
typedef enum {
    ADMIN = 0,
    GESTOR = 1,
}Perfil;

typedef enum{
    PERPETUA,
    SUBSCRICAO_ANUAL,
    OEM,
    EDUCACIONAL,
}TipoLicenca;

typedef enum{
    ATIVA,
    EXPIRADA,
    SUSPENSA,
    REVOGADA,
}EstadoLicenca;
//

typedef struct{
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Atribuicao{
    int id;
    int id_licenca;
    char id_posto[50];
    char responsavel[100];
    Data data_aquisicao;
    int ativa;
    struct Atribuicao *seguinte;

}Atribuicao;

typedef struct user{
    int id;
    char username[50];
    char password[50];
    char nome[50];
    char email[100];
    Perfil perfil;
    int ativo;
    int primeiro_login;
    struct user *seguinte ;
}User;

typedef struct Licenca{
    int id;
    char nome_produto[100];
    char fabricante[100];
    TipoLicenca tipo;
    char chave_atri[100];
    int num_de_postos;
    int postos_usados;
    Data data_de_aq;
    Data data_de_val;
    float custo;
    EstadoLicenca estado;
    Atribuicao *atribuicao;
    struct Licenca *seguinte;
}Licenca;


typedef struct PedidoRenovacao {
    int id;
    int id_licenca;
    char gestor[50];
    int aprovado; // -1 pendente, 0 recusado, 1 aprovado
    struct PedidoRenovacao *seguinte;
} PedidoRenovacao;
#endif 