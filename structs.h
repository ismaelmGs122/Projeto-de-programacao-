
//este bloco via evitar com que o ficheiro seja lido mais do q uma vez pelo compilador 
#ifndef STRUCTS_H
#define STRUCTS_H



// Perfil do utilizador no sistema 
typedef enum {
    ADMIN = 0, // administrador  do programa 
    GESTOR = 1, // gestor do software
}Perfil;

//tipos de licencas possiveis 
typedef enum{
    PERPETUA,       //licenca sem prazo de validade 
    SUBSCRICAO_ANUAL, //licenca com renovacao todos os anos 
    OEM,            //licenca associada ao hardware
    EDUCACIONAL,    //licenca para uso academico
}TipoLicenca;

//Possiveis estados das licencas 
typedef enum{
    ATIVA,          // licenca em uso  
    EXPIRADA,// licenca fora do prazo
    SUSPENSA,// licenca temporariamente suspensa
    REVOGADA,// licenca cancelada definitivamente
}EstadoLicenca;

// estrutura que representa uma data
typedef struct{
    int dia;//dia do mes 
    int mes;//mes do ano    
    int ano;//ano 
} Data;

//estrutura de atribuicoes
typedef struct Atribuicao{
    int id; // id de atribuicao automatico
    int id_licenca; // id da respetiva licenca  a que pertence  
    char id_posto[50];// id  do computador ou maquina onde foi instalado 
    char responsavel[100];// nome do responsavel pela instalacao 
    Data data_aquisicao; // data em que a licenca foi instalada 
    int ativa;// 1 se a instalacao esta ativa, 0 se esta desinstalada
    struct Atribuicao *seguinte; // ponteiro para a proxima atribuicao na lista ligada 
}Atribuicao;


//Estrutura que vai defenir um user 
typedef struct user{
    int id; 
    char username[50]; // nome do usuario 
    char password[50];//password do usuario 
    char nome[50];//nome completo do usuario
    char email[100];//email do usuario
    Perfil perfil;//tipo de utilizador 
    int ativo;
    int primeiro_login;// 1 se ainda nao alterou a password 
    struct user *seguinte ;
}User;

//estrutura q representa uma  licenca 
typedef struct Licenca{
    int id;
    char nome_produto[100]; 
    char fabricante[100];
    TipoLicenca tipo; //tipo de licenca
    char chave_atri[100]; // chave de ativacao da licenca 
    int num_de_postos;// numero maximo de instalacoes permitidas
    int postos_usados;// numero de instalacoes atualmente ativas
    Data data_de_aq;// data em que a licenca foi adquirida
    Data data_de_val;// data em que a licenca expira
    float custo;// custo da licenca em euros
    EstadoLicenca estado;// estado atual da licenca (ativa, expirada, etc)
    Atribuicao *atribuicao;// lista de instalacoes desta licenca
    struct Licenca *seguinte;
}Licenca;

// estrutura que representa um pedido de renovacao de licenca
typedef struct PedidoRenovacao {
    int id;
    int id_licenca;// id da licenca a renova
    char gestor[50];// username do gestor que fez o pedido
    int aprovado; // -1 pendente, 0 recusado, 1 aprovado
    struct PedidoRenovacao *seguinte;
} PedidoRenovacao;
#endif 