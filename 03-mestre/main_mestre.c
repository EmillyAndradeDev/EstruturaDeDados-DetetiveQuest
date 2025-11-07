#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tamanho fixo para a Tabela Hash (simplificacao do nivel mestre)
#define TABELA_HASH_TAMANHO 10

// PARTE 1: ESTRUTURAS DE DADOS 

// 1. Estrutura para Pistas (Arvore BST)
typedef struct PistaNode {
    char *pista;
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// 2. Estrutura para Comodos (Mapa - Arvore Binaria)
typedef struct Sala {
    char *nome;
    char *pista; // Pista associada a este comodo (pode ser NULL apos coleta)
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// 3. Estruturas para Tabela Hash (Associacao Pista/Suspeito)
typedef struct HashEntry {
    char *pista;      // Chave: a pista coletada
    char *suspeito;   // Valor: o suspeito associado
    struct HashEntry *proximo;
} HashEntry;

typedef struct HashTable {
    HashEntry *tabela[TABELA_HASH_TAMANHO];
} HashTable;


// PARTE 2: FUNCOES DA TABELA HASH

// Funcao Hash (simples algoritmo DJB2 para strings)
int hashFunction(const char *chave) {
    unsigned long hash = 5381;
    int c;
    while ((c = *chave++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % TABELA_HASH_TAMANHO;
}

void inserirNaHash(HashTable *hashTable, const char *pista, const char *suspeito) {
    int indice = hashFunction(pista);

    HashEntry *novaEntrada = (HashEntry*)malloc(sizeof(HashEntry));
    if (novaEntrada == NULL) {
        perror("Erro na alocacao de memoria para HashEntry");
        exit(EXIT_FAILURE);
    }
    
    novaEntrada->pista = strdup(pista);
    novaEntrada->suspeito = strdup(suspeito);
    
    // Adiciona no inicio da lista encadeada (encadeamento simples)
    novaEntrada->proximo = hashTable->tabela[indice];
    hashTable->tabela[indice] = novaEntrada;

    printf("[Sistema: Pista '%s' -> Suspeito: %s]\n", pista, suspeito);
}

const char* encontrarSuspeito(HashTable *hashTable, const char *pista) {
    int indice = hashFunction(pista);
    HashEntry *atual = hashTable->tabela[indice];

    // Percorre a lista encadeada no indice
    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->proximo;
    }

    return NULL; 
}


// PARTE 3: FUNCOES BST E MAPA 

Sala* criarSala(const char *nome, const char *pista) {
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        perror("Erro na alocacao de memoria para Sala");
        exit(EXIT_FAILURE);
    }
    novaSala->nome = strdup(nome);
    novaSala->pista = (pista != NULL) ? strdup(pista) : NULL;
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// Funcao auxiliar para criar um novo No de Pista
PistaNode* criarPistaNode(const char *pista) {
    PistaNode *novoNo = (PistaNode*)malloc(sizeof(PistaNode));
    if (novoNo == NULL) {
        perror("Erro na alocacao de memoria para PistaNode");
        exit(EXIT_FAILURE);
    }
    novoNo->pista = strdup(pista);
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

PistaNode* inserirPista(PistaNode *raiz, const char *pista) {
    if (raiz == NULL) {
        return criarPistaNode(pista);
    }
    
    int comparacao = strcmp(pista, raiz->pista);
    
    if (comparacao < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (comparacao > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    } 
    
    return raiz;
}

// Exibe as pistas em ordem alfabética (percurso Em Ordem)
void exibirPistasBST(PistaNode *raiz) {
    if (raiz != NULL) {
        exibirPistasBST(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistasBST(raiz->direita);
    }
}


PistaNode* explorarSalas(Sala *salaAtual, PistaNode *pistasRaiz) {
    char escolha;
    
    printf("\n--- EXPLORACAO DA MANSAO INICIADA ---\n");
    
    // Limpa o buffer de entrada para evitar leitura incorreta de fgets/scanf
    while(getchar() != '\n'); 
    
    while (salaAtual != NULL) {
        printf("\n----------------------------------------------\n");
        printf("Voce esta no comodo: **%s**\n", salaAtual->nome);

        // Coleta e registra a pista
        if (salaAtual->pista != NULL) {
            printf(">> PISTA ENCONTRADA: \"%s\"\n", salaAtual->pista);
            pistasRaiz = inserirPista(pistasRaiz, salaAtual->pista);
            
            // Marca a pista como coletada (para nao coletar de novo)
            // A liberacao real sera feita no liberarMapa e liberarPistas, mas zeramos aqui o ponteiro da sala
            free(salaAtual->pista); 
            salaAtual->pista = NULL;
        } else {
            printf(">> Nenhuma pista nova aqui.\n");
        }
        
        // Menu de Opcoes
        printf("\nPara onde deseja ir?\n");
        if (salaAtual->esquerda != NULL) {
            printf("  [e] Esquerda -> Comodo: %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf("  [d] Direita -> Comodo: %s\n", salaAtual->direita->nome);
        }
        printf("  [s] Sair da Exploracao e Acusar\n");
        printf("Sua escolha: ");
        
        // Le a escolha do usuario
        if (scanf(" %c", &escolha) != 1) {
            while(getchar() != '\n'); 
            printf("\nEntrada invalida. Tente novamente.\n");
            continue;
        }
        
        // Limpa o buffer após a leitura de char
        while(getchar() != '\n'); 

        if (escolha == 's' || escolha == 'S') {
            printf("\nExploracao encerrada. Preparando o julgamento...\n");
            break; 
        } else if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                salaAtual = salaAtual->esquerda; 
            } else {
                printf("\nCaminho bloqueado. Tente outra direcao.\n");
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                salaAtual = salaAtual->direita;
            } else {
                printf("\nCaminho bloqueado. Tente outra direcao.\n");
            }
        } else {
            printf("\nOpcao invalida. Digite 'e', 'd' ou 's'.\n");
        }
    }
    
    return pistasRaiz; 
}


// PARTE 4: FASE DE JULGAMENTO 

// Estrutura auxiliar para contagem recursiva
typedef struct SuspectCount {
    const char *suspeitoAcusado;
    int contador;
    HashTable *hashTable;
} SuspectCount;

// Funcao auxiliar que percorre a BST e consulta a Hash para contar as pistas
void contarPistasPorSuspeito(PistaNode *raiz, SuspectCount *countData) {
    if (raiz != NULL) {
        // Percurso Em Ordem: Esquerda -> Raiz -> Direita (Recursividade)
        contarPistasPorSuspeito(raiz->esquerda, countData);
        
        // Consulta a Hash: Verifica se a pista atual aponta para o acusado
        const char *suspeitoDaPista = encontrarSuspeito(countData->hashTable, raiz->pista);
        
        if (suspeitoDaPista != NULL && strcmp(suspeitoDaPista, countData->suspeitoAcusado) == 0) {
            countData->contador++;
        }
        
        contarPistasPorSuspeito(raiz->direita, countData);
    }
}

void verificarSuspeitoFinal(PistaNode *pistasRaiz, HashTable *hashTable) {
    char acusacao[100];

    printf("\n--------------------------------------------\n");
    printf("     PISTAS COLETADAS (EM ORDEM ALFABETICA)   \n");
    printf("-----------------------------------------------\n");
    if (pistasRaiz != NULL) {
        exibirPistasBST(pistasRaiz);
    } else {
        printf("Nenhuma pista foi coletada. Nao ha evidencias para a acusacao.\n");
        return;
    }
    printf("---------------------------------------------------\n");

    printf("\nQuem e o culpado? (Sugestoes: Sr. Mostarda, Dona Rosa ou Prof. Black)\n");
    printf("Sua acusacao: ");
    
    // Usa fgets para ler nomes compostos com espacos
    if (fgets(acusacao, sizeof(acusacao), stdin) == NULL) {
        printf("\nLeitura de acusacao falhou. Encerrando julgamento.\n");
        return;
    }

    // Limpa a quebra de linha de fgets
    acusacao[strcspn(acusacao, "\n")] = 0; 
    
    if (strlen(acusacao) == 0) {
        printf("\nNenhuma acusacao feita. O caso permanece aberto.\n");
        return;
    }

    // Estrutura para iniciar a contagem
    SuspectCount countData = {
        .suspeitoAcusado = acusacao,
        .contador = 0,
        .hashTable = hashTable
    };

    // Inicia a contagem percorrendo a BST e consultando a Hash
    contarPistasPorSuspeito(pistasRaiz, &countData);

    printf("\n--- VERIFICANDO EVIDENCIAS CONTRA %s ---\n", acusacao);
    printf("Numero de pistas que apontam para %s: %d\n", acusacao, countData.contador);
    
    // Verifica o desfecho (Requisito: pelo menos duas pistas)
    if (countData.contador >= 2) {
        printf("\n** JULGAMENTO BEM-SUCEDIDO! **\n");
        printf("Com %d pistas, a acusacao contra %s e solida! O culpado foi pego.\n", countData.contador, acusacao);
    } else {
        printf("\n** FALTA DE EVIDENCIAS! **\n");
        printf("Apenas %d pista(s) encontrada(s). A prova nao e suficiente para condenar %s.\n", countData.contador, acusacao);
    }
}


// PARTE 5: LIMPEZA DE MEMORIA 

void liberarMapa(Sala *sala) {
    if (sala != NULL) {
        liberarMapa(sala->esquerda);
        liberarMapa(sala->direita);
        free(sala->nome);
        if (sala->pista != NULL) { free(sala->pista); } 
        free(sala);      
    }
}

void liberarPistas(PistaNode *raiz) {
    if (raiz != NULL) {
        liberarPistas(raiz->esquerda);
        liberarPistas(raiz->direita);
        free(raiz->pista);
        free(raiz);
    }
}

void liberarHash(HashTable *hashTable) {
    for (int i = 0; i < TABELA_HASH_TAMANHO; i++) {
        HashEntry *atual = hashTable->tabela[i];
        HashEntry *temp;
        while (atual != NULL) {
            temp = atual;
            atual = atual->proximo;
            free(temp->pista);
            free(temp->suspeito);
            free(temp);
        }
    }
}


// PARTE 6: FUNCAO PRINCIPAL (main) 
int main() {
    printf("--------------------------------------------\n");
    printf("  DETECTIVE QUEST - CAPITULO FINAL (MESTRE) \n");
    printf("--------------------------------------------\n");
    
    // 1. PISTAS E SUSPEITOS
    const char *pista1 = "O punhal esta faltando na Colecao.";    // Sr. Mostarda
    const char *pista2 = "A luva de cetim estava molhada.";       // Dona Rosa
    const char *pista3 = "Os oculos do Professor foram quebrados."; // Prof. Black
    const char *pista4 = "Um botao dourado estava caido perto da porta."; // Sr. Mostarda (2a pista!)
    const char *pista5 = "Um perfume floral forte no ar.";        // Dona Rosa
    const char *pista6 = "O livro de quimica estava aberto na pagina 42."; // Prof. Black
    
    // 2. MONTAGEM DA MANSAO (MAPA - ARVORE BINARIA)
    Sala *hall = criarSala("Hall de Entrada", pista1);
    hall->esquerda = criarSala("Sala de Estar", pista2);
    hall->direita = criarSala("Biblioteca", pista3);
    
    hall->esquerda->esquerda = criarSala("Cozinha", NULL); 
    hall->esquerda->direita = criarSala("Jardim de Inverno", pista4);
    hall->direita->esquerda = criarSala("Quarto Principal", pista5);
    hall->direita->direita = criarSala("Sala de Jantar", NULL);

    hall->direita->esquerda->esquerda = criarSala("Escritorio", pista6);
    hall->direita->esquerda->direita = criarSala("Sala de Musica", NULL); 
    
    // 3. MONTAGEM DA TABELA HASH (ASSOCIACAO PISTA -> SUSPEITO)
    HashTable suspeitosHash = {0};
    printf("\n--- Mapeamento de Pistas e Suspeitos ---\n");
    inserirNaHash(&suspeitosHash, pista1, "Sr. Mostarda");
    inserirNaHash(&suspeitosHash, pista2, "Dona Rosa");
    inserirNaHash(&suspeitosHash, pista3, "Prof. Black");
    inserirNaHash(&suspeitosHash, pista4, "Sr. Mostarda"); 
    inserirNaHash(&suspeitosHash, pista5, "Dona Rosa");
    inserirNaHash(&suspeitosHash, pista6, "Prof. Black");
    printf("----------------------------------------\n");
    
    // 4. EXPLORACAO E COLETA DE PISTAS (BST)
    PistaNode *pistasColetadas = NULL;
    pistasColetadas = explorarSalas(hall, pistasColetadas);
    
    // 5. JULGAMENTO FINAL
    verificarSuspeitoFinal(pistasColetadas, &suspeitosHash);

    // 6. LIMPEZA DE MEMORIA
    liberarPistas(pistasColetadas);
    liberarMapa(hall);
    liberarHash(&suspeitosHash);
    
    return 0;
}