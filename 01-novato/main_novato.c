#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

// 1. Definicao da Estrutura (Requisito: Structs) 
typedef struct Sala {
    char *nome;
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// 2. Funcoes de Suporte (Requisito: Modularizacao e Documentacao) 
Sala* criarSala(const char *nome) {
    // Alocacao dinamica de memoria para a nova Sala
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    
    if (novaSala == NULL) {
        // Trata erro de alocacao
        perror("Erro na alocacao de memoria para a sala");
        exit(EXIT_FAILURE); 
    }
    
    // Aloca memoria para a string e copia o nome.
    // strdup e uma funcao conveniente para duplicar strings (depende de string.h).
    novaSala->nome = strdup(nome);
    if (novaSala->nome == NULL) {
        perror("Erro na alocacao de memoria para o nome da sala");
        free(novaSala);
        exit(EXIT_FAILURE);
    }

    // Inicializa os ponteiros dos caminhos
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

void explorarSalas(Sala *salaAtual) {
    char escolha;
    
    printf("\n--- INICIO DA EXPLORACAO ---\n");
    
    // Loop de exploracao continua
    while (salaAtual != NULL) {
        // Exibir a sala atual (Requisito: exibir o nome de cada sala visitada)
        printf("\nVoce esta no comodo: **%s**\n", salaAtual->nome);

        // Verifica se e um no-folha (Comodo sem caminhos)
        if (salaAtual->esquerda == NULL && salaAtual->direita == NULL) {
            printf("Fim da linha! Este comodo nao tem mais saidas. O detetive encontrou o fim da exploracao neste caminho.\n");
            break; // Sai do loop
        }
        
        // Menu de Opcoes e Navegacao 
        printf("Para onde deseja ir?\n");
        if (salaAtual->esquerda != NULL) {
            printf("  [e] Esquerda -> Comodo: %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf("  [d] Direita -> Comodo: %s\n", salaAtual->direita->nome);
        }
        printf("  [s] Sair do Jogo\n");
        printf("Sua escolha: ");
        
        // Le a escolha do usuario
        if (scanf(" %c", &escolha) != 1) {
            // Limpa o buffer de entrada e continua
            while(getchar() != '\n'); 
            continue;
        }

        //  Controle das Decisoes (Requisito: Operadores Condicionais) 
        if (escolha == 's' || escolha == 'S') {
            printf("\nExploracao encerrada. Ate logo, Detetive!\n");
            break; // Sai do loop
        } else if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda != NULL) {
                // Move para a proxima sala a esquerda
                salaAtual = salaAtual->esquerda; 
            } else {
                printf("\nNao ha caminho a esquerda nesta sala. Tente novamente.\n");
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita != NULL) {
                // Move para a proxima sala a direita
                salaAtual = salaAtual->direita;
            } else {
                printf("\nNao ha caminho a direita nesta sala. Tente novamente.\n");
            }
        } else {
            printf("\nOpcao invalida. Digite 'e', 'd' ou 's'.\n");
        }
    }
}

void liberarMapa(Sala *sala) {
    if (sala != NULL) {
        // Percurso Pos-Ordem para liberacao
        liberarMapa(sala->esquerda);
        liberarMapa(sala->direita);
        
        // Libera o nome da sala (alocado com strdup)
        free(sala->nome); 
        // Libera a propria struct
        free(sala);      
    }
}


// 3. Funcao Principal 
int main() {
    printf("Bem-vindo(a) ao Detective Quest - Mapeamento da Mansao!\n");
    
    // 1. Criacao Manual da Estrutura da Mansao (Requisito: Simplificacao Novato)
    
    // Nivel 0 (Raiz)
    Sala *hall = criarSala("Hall de Entrada");
    
    // Nivel 1
    hall->esquerda = criarSala("Sala de Estar");
    hall->direita = criarSala("Biblioteca");
    
    // Nivel 2
    hall->esquerda->esquerda = criarSala("Cozinha"); // Caminho sem saida (folha)
    hall->esquerda->direita = criarSala("Jardim de Inverno");
    hall->direita->esquerda = criarSala("Quarto Principal");
    hall->direita->direita = criarSala("Sala de Jantar"); // Caminho sem saida (folha)

    // Nivel 3 (Mais nos para mostrar navegacao)
    hall->esquerda->direita->esquerda = criarSala("Estufa"); // Caminho sem saida (folha)
    hall->direita->esquerda->direita = criarSala("Sala de Musica"); // Caminho sem saida (folha
    
    // 2. Inicio da Exploracao 
    explorarSalas(hall);
    
    // 3. Limpeza da Memoria
    liberarMapa(hall);
    
    return 0;
}