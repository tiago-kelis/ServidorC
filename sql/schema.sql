-- Criação do banco e tabela principal

CREATE DATABASE IF NOT EXISTS crud_db
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;

USE crud_db;

CREATE TABLE IF NOT EXISTS registros (
    id        INT AUTO_INCREMENT PRIMARY KEY,
    nome      VARCHAR(100) NOT NULL,
    email     VARCHAR(150),
    criado_em TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Usuário dedicado (opcional)
-- CREATE USER 'crud_user'@'localhost' IDENTIFIED BY 'senha123';
-- GRANT ALL PRIVILEGES ON crud_db.* TO 'crud_user'@'localhost';
-- FLUSH PRIVILEGES;