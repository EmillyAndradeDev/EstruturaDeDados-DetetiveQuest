# 🕵️‍♂️ EstruturaDeDados-DetetiveQuest: Projeto de Investigação em C com Estruturas de Dados

## 🎯 Visão Geral do Projeto

Este projeto simula a lógica central do jogo **Detetive Quest**, onde o jogador explora uma mansão, coleta pistas e resolve um mistério. O objetivo principal é demonstrar a aplicação prática de três estruturas de dados essenciais em **C** para diferentes finalidades do jogo: **navegação**, **organização** e **associação eficiente** de dados.

---

## 🚀 Status do Desenvolvimento 

| Nível | Status | Estruturas e Conceitos Aplicados |
| :--- | :--- | :--- |
| **Novato** | ✅ Concluído | **Árvore Binária** (Mapa), **Structs**, **Alocação Dinâmica**, **Percursos** (Pré, Em, Pós-Ordem). |
| **Aventureiro** | ✅ Concluído | **Árvore BST** (Pistas), **Strings** (`strcmp`, `strdup`), **Navegação Interativa**, **Recursividade** na inserção e exibição. |
| **Mestre** | ✅ Concluído | **Tabela Hash** (Suspeitos), **Função Hash** (DJB2), **Encadeamento** para colisões, **Contagem de Pistas** para desfecho. |

---

## ✨ Funcionalidades por Nível

### ✅ Nível Novato: O Mapa da Mansão

O Nível Novato estabelece a estrutura de navegação do jogo, simulando o mapa da mansão como uma Árvore Binária.

* **Estrutura Base:** Criação da `struct` Sala (nome do cômodo e ponteiros `esquerda`/`direita`).
* **Armazenamento:** Uso de uma **Árvore Binária** estática, montada com alocação dinâmica (`malloc`).
* **Funcionalidade Principal:** Implementação da **navegação interativa** (`e` ou `d`) a partir do "Hall de Entrada" e demonstração dos **três percursos** (Pré-Ordem, Em Ordem, Pós-Ordem).

### ✅ Nível Aventureiro: Coleta e Organização de Pistas

O Nível Aventureiro integra a coleta de informações, utilizando uma BST para organizar as pistas.

* **Expansão da Estrutura:** A `struct Sala` passa a incluir um campo `pista` associado.
* **Nova Estrutura:** Criação da `struct PistaNode` para a **Árvore Binária de Busca (BST)**.
* **Coleta de Dados:** Implementação da função `inserirPista()`, que adiciona as pistas coletadas à BST, utilizando `strcmp` para garantir a **ordem alfabética**.
* **Visualização:** Implementação do percurso **Em Ordem** na BST para exibir todas as pistas coletadas de forma ordenada ao jogador.

### ✅ Nível Mestre: O Sistema de Julgamento Final

O Nível Mestre consolida o sistema, adicionando a Tabela Hash para a resolução do mistério de forma eficiente.

* **Estrutura Final:** Criação da **Tabela Hash** com **encadeamento** para associar Pistas (chave) a Suspeitos (valor).
* **Lógica de Jogo:** A exploração da mansão (Árvore Binária) alimenta a BST (Pistas Coletadas).
* **Resolução do Caso:** O sistema consulta a Tabela Hash para verificar a qual suspeito pertence cada pista na BST.
* **Verificação de Hipótese:** O programa solicita a acusação final do jogador e usa um contador para verificar se há **pelo menos duas pistas** que sustentam a acusação, exibindo o desfecho lógico.

---
## 📁 Estrutura do Projeto (Modularização)

O projeto é organizado em diretórios, cada um contendo a solução para o nível correspondente.

```bash
EstruturaDeDados-DetetiveQuest/
├── .gitignore
├── README.md
├── 01-novato/
│   └── main_novato.c
├── 02-aventureiro/
│   └── main_aventureiro.c
└── 03-mestre/
    └── main_mestre.c
```
---

## ⚙️ Como Compilar e Executar (Geral)

Para rodar qualquer nível do projeto, é necessário ter o compilador **GCC** instalado no sistema. O processo é o mesmo para todos os níveis, variando apenas o nome do arquivo-fonte.

### 1. Navegação no Terminal

Abra o seu terminal e navegue até a pasta do nível que deseja testar:

```bash
# Exemplo para o Nível Mestre
cd DetectiveQuest/03-mestre
```

### 2. Compilação do Código

Use o ```gcc``` para compilar o arquivo ```C``` e gerar o executável (convenção ```-o jogo```).

| **Nível** | Comando de Compilação |
| :--: | :--: |
| **Novato** | ```gcc main_novato.c -o jogo``` |
| **Aventureiro** | ```gcc main_aventureiro.c -o jogo``` |
| **Mestre** | ```gcc main_mestre.c -o jogo``` |

### 3. Execução do Programa

Execute o arquivo compilado no terminal:

```bash
./jogo
```

O programa iniciará a simulação da exploração, solicitando as escolhas de navegação do usuário.