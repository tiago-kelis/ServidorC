# Servidor C com MySQL – CRUD Genérico

## Visão Geral

Servidor em linguagem C que implementa operações **CRUD** (Create, Read, Update, Delete) utilizando o conector oficial do MySQL (`libmysqlclient`). O projeto expõe uma interface de linha de comando (CLI) para manipulação de registros em uma tabela genérica.

---

## Estrutura do Projeto

```
servidorC\
├── .vscode\
│   └── c_cpp_properties.json   # Configuração do IntelliSense no VS Code
├── include\
│   └── db.h                    # Cabeçalho: structs, defines e protótipos
├── src\
│   ├── main.c                  # Ponto de entrada e menu CLI
│   └── db.c                    # Implementação das operações CRUD
├── sql\
│   └── schema.sql              # Script de criação do banco e tabela
├── bin\
│   ├── crud_server.exe         # Executável gerado após compilação
│   ├── libmysql.dll            # DLL do MySQL (copiar de MySQL Server\lib)
│   └── libmcfgthread-2.dll     # DLL do MinGW (copiar de mingw64\bin)
├── lib\                        # (opcional) DLLs alternativas
├── Makefile                    # Script de compilação
└── README.md                   # Documentação do projeto
```

---

## Requisitos

| Dependência            | Versão   |
| ---------------------- | -------- |
| GCC (MinGW-w64 64-bit) | 16.x+    |
| MySQL Server           | 9.0+     |
| VS Code (opcional)     | qualquer |

---

## Configuração do Banco de Dados

### 1. Criar banco e tabela

```powershell
mysql -u root -p < sql\schema.sql
```

Ou manualmente no MySQL:

```sql
CREATE DATABASE IF NOT EXISTS crud_db CHARACTER SET utf8mb4;
USE crud_db;

CREATE TABLE IF NOT EXISTS registros (
    id        INT AUTO_INCREMENT PRIMARY KEY,
    nome      VARCHAR(100) NOT NULL,
    email     VARCHAR(150),
    criado_em TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE USER 'crud_user'@'localhost' IDENTIFIED BY 'senha123';
GRANT ALL PRIVILEGES ON crud_db.* TO 'crud_user'@'localhost';
FLUSH PRIVILEGES;
```

### 2. Credenciais em `include\db.h`

```c
#define DB_HOST     "localhost"
#define DB_USER     "crud_user"
#define DB_PASSWORD "senha123"
#define DB_NAME     "crud_db"
#define DB_PORT     3306
```

---

## Compilação

```powershell
C:\mingw64\mingw64\bin\gcc.exe src/main.c src/db.c -o bin/crud_server.exe -Iinclude -I"C:/Program Files/MySQL/MySQL Server 9.0/include" -L"C:/Program Files/MySQL/MySQL Server 9.0/lib" -lmysql
```

---

## DLLs necessárias em `bin\`

Copie as DLLs para a pasta `bin\` antes de executar:

```powershell
copy "C:\Program Files\MySQL\MySQL Server 9.0\lib\libmysql.dll" bin\
copy "C:\mingw64\mingw64\bin\libmcfgthread-2.dll" bin\
```

---

## Execução

```powershell
.\bin\crud_server.exe
```

Menu interativo:

```
=== CRUD MySQL em C ===
1. Inserir registro
2. Listar todos
3. Buscar por ID
4. Atualizar registro
5. Deletar registro
0. Sair
```

---

## Operações CRUD

| Opção | Operação   | Função C         | Descrição                  |
| ----- | ---------- | ---------------- | -------------------------- |
| 1     | **Create** | `db_inserir()`   | Insere novo registro       |
| 2     | **Read**   | `db_listar()`    | Lista todos os registros   |
| 3     | **Read**   | `db_buscar()`    | Busca registro por ID      |
| 4     | **Update** | `db_atualizar()` | Atualiza nome/email por ID |
| 5     | **Delete** | `db_deletar()`   | Remove registro por ID     |

---

## Segurança

> ⚠️ Este projeto usa `mysql_real_escape_string()` para sanitizar entradas e evitar SQL Injection. Para produção, considere também **Prepared Statements** com a API `MYSQL_STMT`.

---

## Licença

MIT License – uso livre para fins educacionais e comerciais.
