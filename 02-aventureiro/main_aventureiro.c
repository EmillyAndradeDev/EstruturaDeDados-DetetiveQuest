#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

// PARTE 1: Estruturas de Dados 

// 1. Estrutura para os Nos da Arvore de Pistas (BST)

typedef struct PistaNode {
    char *pista; // Conteudo da pista (string)
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// 2. Estrutura para os Comodos da Mansao (Mapa)

typedef struct Sala {
    char *nome;
    char *pista; // Pista associada a este comodo (pode ser NULL)
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// PARTE 2: Funcoes do Mapa da Mansao 

Sala* criarSala(const char *nome, const char *pista) {
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    
    if (novaSala == NULL) {
        perror("Erro na alocacao de memoria para Sala");
        exit(EXIT_FAILURE);
    }
    
    // Aloca e copia o nome
    novaSala->nome = strdup(nome);
    
    // Aloca e copia a pista, se existir. Se nao, define como NULL.
    if (pista != NULL) {
        novaSala->pista = strdup(pista);
    } else {
        novaSala->pista = NULL;
    }

    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

// PARTE 3: Funcoes da Arvore de Pistas (BST) 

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
    // 1. Caso base: se a arvore (ou subarvore) estiver vazia, cria o no.
    if (raiz == NULL) {
        return criarPistaNode(pista);
    }
    
    // 2. Compara a nova pista com o no atual para decidir o caminho (Recursividade)
    // strcmp retorna: < 0 se a primeira string for menor (alfabeticamente)
    //                > 0 se a primeira string for maior (alfabeticamente)
    //                = 0 se as strings forem iguais (ignorar duplicadas)
    int comparacao = strcmp(pista, raiz->pista);
    
    if (comparacao < 0) {
        // Pista alfabeticamente menor vai para a esquerda
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (comparacao > 0) {
        // Pista alfabeticamente maior vai para a direita
        raiz->direita = inserirPista(raiz->direita, pista);
    } 
    // Se comparacao == 0, a pista ja existe; nao faz nada.
    
    return raiz;
}

void exibirPistas(PistaNode *raiz) {
    if (raiz != NULL) {
        // 1. Recursivamente a esquerda
        exibirPistas(raiz->esquerda);
        
        // 2. Visita a raiz (imprime a pista)
        printf("- %s\n", raiz->pista);
        
        // 3. Recursivamente a direita
        exibirPistas(raiz->direita);
    }
}

//  PARTE 4: Logica do Jogo e Exploracao 

PistaNode* explorarSalasComPistas(Sala *salaAtual, PistaNode *pistasRaiz) {
    char escolha;
    
    printf("\n--- EXPLORACAO DA MANSAO INICIADA ---\n");
    
    while (salaAtual != NULL) {
        printf("\nVoce esta no comodo: **%s**\n", salaAtual->nome);

        // Verifica e coleta a pista
        if (salaAtual->pista != NULL) {
            printf(">> ENCONTRADA: Ha uma pista neste comodo: \"%s\"\n", salaAtual->pista);
            // Adiciona a pista a BST
            pistasRaiz = inserirPista(pistasRaiz, salaAtual->pista);
            // Marca a pista como coletada (para nao coletar de novo)
            free(salaAtual->pista);
            salaAtual->pista = NULL;
        } else {
            printf(">> Nenhuma pista encontrada aqui.\n");
        }
        
        // Menu de Opcoes 
        printf("\nPara onde deseja ir?\n");
        if (salaAtual->esquerda != NULL) {
            printf("  [e] Esquerda -> Comodo: %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf("  [d] Direita -> Comodo: %s\n", salaAtual->direita->nome);
        }
        printf("  [s] Sair da Exploracao\n");
        printf("Sua escolha: ");
        
        if (scanf(" %c", &escolha) != 1) {
            // Limpa o buffer em caso de erro
            while(getchar() != '\n'); 
            continue;
        }

        if (escolha == 's' || escolha == 'S') {
            printf("\nOpcao 'Sair' escolhida.\n");
            break; // Sai do loop
        } else if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                salaAtual = salaAtual->esquerda; 
            } else {
                printf("\nNao ha caminho a esquerda nesta sala.\n");
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                salaAtual = salaAtual->direita;
            } else {
                printf("\nNao ha caminho a direita nesta sala.\n");
            }
        } else {
            printf("\nOpcao invalida. Digite 'e', 'd' ou 's'.\n");
        }
    }
    
    return pistasRaiz; // Retorna a BST atualizada
}


// PARTE 5: Limpeza de Memoria 

void liberarMapa(Sala *sala) {
    if (sala != NULL) {
        liberarMapa(sala->esquerda);
        liberarMapa(sala->direita);
        free(sala->nome); 
        // A pista e liberada no momento da coleta, mas se houver alguma nao coletada, libera agora
        if (sala->pista != NULL) { 
            free(sala->pista);
        }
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


// PARTE 6: Funcao Principal
int main() {
    printf("--- Detective Quest: Nivel Aventureiro ---\n");
    printf("Hora de explorar a mansao e coletar pistas!\n");
    
    // 1. Criacao Manual da Estrutura da Mansao com Pistas (Requisito: Mapa Fixo)
    
    // Raiz
    Sala *hall = criarSala("Hall de Entrada", "A carta estava rasgada ao meio.");
    
    // Nivel 1
    hall->esquerda = criarSala("Sala de Estar", "O Sr. Mostarda usava luvas azuis.");
    hall->direita = criarSala("Biblioteca", "O castical ainda estava quente.");
    
    // Nivel 2
    hall->esquerda->esquerda = criarSala("Cozinha", "Nenhuma pista aqui."); // Sem pista
    hall->esquerda->direita = criarSala("Jardim de Inverno", "Um bilhete dizia 'Me encontre no sul'.");
    hall->direita->esquerda = criarSala("Quarto Principal", "Um brinco de perola foi encontrado no chao.");
    hall->direita->direita = criarSala("Sala de Jantar", "A Srta. Scarlett tinha um corte no braco.");
    
    // Nivel 3
    hall->direita->esquerda->esquerda = criarSala("Banheiro", "A chave do escritorio sumiu.");
    hall->direita->esquerda->direita = criarSala("Sala de Musica", NULL); // Sem pista
    
    // 2. Inicializa a Arvore de Pistas (BST)
    PistaNode *pistasColetadas = NULL;
    
    // 3. Inicia a Exploracao
    pistasColetadas = explorarSalasComPistas(hall, pistasColetadas);
    
    // 4. Exibe o Relatorio Final (Requisito: Exibir em ordem alfabetica)
    printf("\n--------------------------------------------\n");
    printf("      RELATORIO FINAL DE PISTAS COLETADAS     \n");
    printf("---------------------------------------------\n");
    if (pistasColetadas != NULL) {
        exibirPistas(pistasColetadas);
    } else {
        printf("Nenhuma pista foi coletada.\n");
    }
    printf("----------------------------------------------\n");

    // 5. Limpeza de Memoria
    liberarPistas(pistasColetadas);
    liberarMapa(hall);
    
    return 0;
}