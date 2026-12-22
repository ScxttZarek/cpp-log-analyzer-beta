# C++ Log Analyzer — Beta

![Status](https://img.shields.io/badge/status-BETA-orange) ![Versão](https://img.shields.io/badge/vers%C3%A3o-0.1.0--beta.1-blue)

> **EM DESENVOLVIMENTO.** Projeto experimental de portfólio. Ainda sujeito a bugs e mudanças; não recomendado para uso crítico.

Lê um arquivo de log local e conta linhas cujo primeiro token é INFO, WARN, WARNING ou ERROR (também aceita colchetes e minúsculas). Outras linhas são contadas separadamente. Não muda o arquivo.

## Requisitos

Compilador C++17 (GCC, Clang ou equivalente).

## Como executar

```bash
g++ -std=c++17 -Wall -Wextra -O2 main.cpp -o log-analyzer
./log-analyzer exemplo.log
```

## Testes

```bash
./log-analyzer --self-test
```

## Próximos passos

Suporte a formatos com timestamps e exportação de relatórios.

---
Desenvolvimento: ScxttZarek · v0.1.0-beta.1
