#ifndef DB_H
#define DB_H

#include <mysql.h>

/* ── Configuração da conexão ── */
#define DB_HOST "localhost"
#define DB_USER "crud_user"
#define DB_PASSWORD "senha123"
#define DB_NAME "crud_db"
#define DB_PORT 3306

/* ── Struct de registro ── */
typedef struct
{
    int id;
    char nome[100];
    char email[150];
    char criado_em[32];
} Registro;

/* ── Protótipos ── */
MYSQL *db_conectar(void);
void db_desconectar(MYSQL *conn);

void db_inserir(MYSQL *conn);
void db_listar(MYSQL *conn);
void db_buscar(MYSQL *conn);
void db_atualizar(MYSQL *conn);
void db_deletar(MYSQL *conn);

#endif /* DB_H */