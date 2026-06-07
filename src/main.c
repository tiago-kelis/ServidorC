#include <stdio.h>
#include <stdlib.h>
#include "db.h"

static void menu(void)
{
    printf("\n=== CRUD MySQL em C ===\n");
    printf("1. Inserir registro\n");
    printf("2. Listar todos\n");
    printf("3. Buscar por ID\n");
    printf("4. Atualizar registro\n");
    printf("5. Deletar registro\n");
    printf("0. Sair\n");
    printf("Opção: ");
}

int main(void)
{
    MYSQL *conn = db_conectar();
    int opcao;

    do
    {
        menu();
        scanf("%d", &opcao);
        getchar(); /* consome '\n' */

        switch (opcao)
        {
        case 1:
            db_inserir(conn);
            break;
        case 2:
            db_listar(conn);
            break;
        case 3:
            db_buscar(conn);
            break;
        case 4:
            db_atualizar(conn);
            break;
        case 5:
            db_deletar(conn);
            break;
        case 0:
            printf("Encerrando...\n");
            break;
        default:
            printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    db_desconectar(conn);
    return 0;
}