#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "db.h"

/* ──────────────────────────────────────────
   Conexão / Desconexão
   ────────────────────────────────────────── */

MYSQL *db_conectar(void)
{
    MYSQL *conn = mysql_init(NULL);
    if (conn == NULL)
    {
        fprintf(stderr, "Erro: mysql_init() falhou\n");
        exit(1);
    }

    if (!mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASSWORD,
                            DB_NAME, DB_PORT, NULL, 0))
    {
        fprintf(stderr, "Erro de conexão: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    /* Define charset para evitar problemas com acentos */
    mysql_set_character_set(conn, "utf8mb4");

    printf("[DB] Conectado ao MySQL em %s/%s\n\n", DB_HOST, DB_NAME);
    return conn;
}

void db_desconectar(MYSQL *conn)
{
    mysql_close(conn);
    printf("[DB] Conexão encerrada.\n");
}

/* ──────────────────────────────────────────
   CREATE – Inserir registro
   ────────────────────────────────────────── */

void db_inserir(MYSQL *conn)
{
    char nome[100], email[150];
    char nome_esc[201], email_esc[301];
    char query[512];

    printf("Nome  : ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Email : ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    /* Sanitiza entradas para evitar SQL Injection */
    mysql_real_escape_string(conn, nome_esc, nome, strlen(nome));
    mysql_real_escape_string(conn, email_esc, email, strlen(email));

    snprintf(query, sizeof(query),
             "INSERT INTO registros (nome, email) VALUES ('%s', '%s')",
             nome_esc, email_esc);

    if (mysql_query(conn, query))
    {
        fprintf(stderr, "Erro ao inserir: %s\n", mysql_error(conn));
        return;
    }

    printf("✓ Registro inserido com ID %llu\n",
           (unsigned long long)mysql_insert_id(conn));
}

/* ──────────────────────────────────────────
   READ – Listar todos os registros
   ────────────────────────────────────────── */

void db_listar(MYSQL *conn)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT id, nome, email, criado_em FROM registros ORDER BY id"))
    {
        fprintf(stderr, "Erro ao listar: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL)
    {
        fprintf(stderr, "Erro ao obter resultado: %s\n", mysql_error(conn));
        return;
    }

    printf("\n%-6s %-25s %-35s %-20s\n", "ID", "Nome", "Email", "Criado em");
    printf("%-6s %-25s %-35s %-20s\n",
           "------", "-------------------------",
           "-----------------------------------", "--------------------");

    while ((row = mysql_fetch_row(res)) != NULL)
    {
        printf("%-6s %-25s %-35s %-20s\n",
               row[0], row[1],
               row[2] ? row[2] : "(vazio)",
               row[3] ? row[3] : "");
    }

    printf("\nTotal: %llu registro(s)\n",
           (unsigned long long)mysql_num_rows(res));

    mysql_free_result(res);
}

/* ──────────────────────────────────────────
   READ – Buscar por ID
   ────────────────────────────────────────── */

void db_buscar(MYSQL *conn)
{
    int id;
    char query[256];
    MYSQL_RES *res;
    MYSQL_ROW row;

    printf("ID a buscar: ");
    scanf("%d", &id);
    getchar(); /* consome '\n' */

    snprintf(query, sizeof(query),
             "SELECT id, nome, email, criado_em FROM registros WHERE id = %d", id);

    if (mysql_query(conn, query))
    {
        fprintf(stderr, "Erro ao buscar: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL)
    {
        fprintf(stderr, "Erro ao obter resultado: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(res);
    if (row == NULL)
    {
        printf("Nenhum registro encontrado com ID %d\n", id);
    }
    else
    {
        printf("\n  ID        : %s\n", row[0]);
        printf("  Nome      : %s\n", row[1]);
        printf("  Email     : %s\n", row[2] ? row[2] : "(vazio)");
        printf("  Criado em : %s\n", row[3] ? row[3] : "");
    }

    mysql_free_result(res);
}

/* ──────────────────────────────────────────
   UPDATE – Atualizar registro por ID
   ────────────────────────────────────────── */

void db_atualizar(MYSQL *conn)
{
    int id;
    char nome[100], email[150];
    char nome_esc[201], email_esc[301];
    char query[512];

    printf("ID a atualizar: ");
    scanf("%d", &id);
    getchar();

    printf("Novo nome  : ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Novo email : ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    mysql_real_escape_string(conn, nome_esc, nome, strlen(nome));
    mysql_real_escape_string(conn, email_esc, email, strlen(email));

    snprintf(query, sizeof(query),
             "UPDATE registros SET nome = '%s', email = '%s' WHERE id = %d",
             nome_esc, email_esc, id);

    if (mysql_query(conn, query))
    {
        fprintf(stderr, "Erro ao atualizar: %s\n", mysql_error(conn));
        return;
    }

    unsigned long long afetados = (unsigned long long)mysql_affected_rows(conn);
    if (afetados == 0)
        printf("Nenhum registro com ID %d foi encontrado.\n", id);
    else
        printf("✓ Registro %d atualizado.\n", id);
}

/* ──────────────────────────────────────────
   DELETE – Deletar registro por ID
   ────────────────────────────────────────── */

void db_deletar(MYSQL *conn)
{
    int id;
    char query[256];
    char confirmacao[4];

    printf("ID a deletar: ");
    scanf("%d", &id);
    getchar();

    printf("Confirma exclusão do ID %d? (s/n): ", id);
    fgets(confirmacao, sizeof(confirmacao), stdin);

    if (confirmacao[0] != 's' && confirmacao[0] != 'S')
    {
        printf("Operação cancelada.\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM registros WHERE id = %d", id);

    if (mysql_query(conn, query))
    {
        fprintf(stderr, "Erro ao deletar: %s\n", mysql_error(conn));
        return;
    }

    unsigned long long afetados = (unsigned long long)mysql_affected_rows(conn);
    if (afetados == 0)
        printf("Nenhum registro com ID %d foi encontrado.\n", id);
    else
        printf("✓ Registro %d deletado.\n", id);
}