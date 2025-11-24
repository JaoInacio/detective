#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Definições de constantes
#define MAX_NOME 50
#define MAX_PISTA 100
#define TAMANHO_HASH 10
#define MAX_SUSPEITOS 5

// Estruturas para todos os níveis
typedef struct Sala {
    char nome[MAX_NOME];
    char pista[MAX_PISTA];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

typedef struct NoPista {
    char pista[MAX_PISTA];
    struct NoPista *esquerda;
    struct NoPista *direita;
} NoPista;

typedef struct EntradaHash {
    char pista[MAX_PISTA];
    char suspeito[MAX_NOME];
    struct EntradaHash *proximo;
} EntradaHash;

typedef struct {
    EntradaHash *tabela[TAMANHO_HASH];
    int quantidade;
} TabelaHash;

// Variáveis globais
Sala *raiz = NULL;
NoPista *arvorePistas = NULL;
TabelaHash tabelaHash;
char suspeitos[MAX_SUSPEITOS][MAX_NOME] = {
    "James", "Maria", "Carlos", "Ana", "Roberto"
};
int pistasColetadas = 0;
char pistasEncontradas[20][MAX_PISTA]; // Array para armazenar pistas coletadas

// Protótipos de funções
void inicializarSistema();
unsigned int hash(const char *chave);
void inicializarTabelaHash();
int inserirNaHash(const char *pista, const char *suspeito);
const char* encontrarSuspeito(const char *pista);
void liberarTabelaHash();

// Funções para árvore de salas
Sala* criarSala(const char *nome, const char *pista);
void construirMansao();
void liberarArvore(Sala *raiz);

// Funções para BST de pistas
NoPista* criarNoPista(const char *pista);
NoPista* inserirPista(NoPista *raiz, const char *pista);
void exibirPistasOrdenadas(NoPista *raiz);
void liberarArvorePistas(NoPista *raiz);

// Nível 1 - Novato
void explorarSalasNivel1(Sala *atual);

// Nível 2 - Aventureiro
void explorarSalasComPistas(Sala *atual);

// Nível 3 - Mestre
void explorarSalasComSuspeitos(Sala *atual);
void verificarSuspeitoFinal();
int contarPistasPorSuspeito(const char *suspeito);

// Funções auxiliares
void limparBuffer();
void exibirMenuPrincipal();

/**
 * Função hash simples para transformar string em índice
 */
unsigned int hash(const char *chave) {
    unsigned int valor = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        valor = (valor * 31 + chave[i]) % TAMANHO_HASH;
    }
    return valor;
}

/**
 * Inicializa a tabela hash
 */
void inicializarTabelaHash() {
    for (int i = 0; i < TAMANHO_HASH; i++) {
        tabelaHash.tabela[i] = NULL;
    }
    tabelaHash.quantidade = 0;
    
    // Pré-inserir algumas associações pista-suspeito
    inserirNaHash("Livro rasgado", "James");
    inserirNaHash("Mancha de vinho", "Maria");
    inserirNaHash("Carta queimada", "Carlos");
    inserirNaHash("Relógio parado", "Ana");
    inserirNaHash("Corda quebrada", "Roberto");
    inserirNaHash("Pé de cabra", "James");
    inserirNaHash("Digital na janela", "Maria");
    inserirNaHash("Papel amassado", "Carlos");
}

/**
 * Insere uma associação pista-suspeito na tabela hash
 */
int inserirNaHash(const char *pista, const char *suspeito) {
    unsigned int indice = hash(pista);
    
    EntradaHash *novaEntrada = malloc(sizeof(EntradaHash));
    if (!novaEntrada) return 0;
    
    strcpy(novaEntrada->pista, pista);
    strcpy(novaEntrada->suspeito, suspeito);
    novaEntrada->proximo = tabelaHash.tabela[indice];
    tabelaHash.tabela[indice] = novaEntrada;
    tabelaHash.quantidade++;
    
    return 1;
}

/**
 * Encontra o suspeito associado a uma pista
 */
const char* encontrarSuspeito(const char *pista) {
    unsigned int indice = hash(pista);
    EntradaHash *atual = tabelaHash.tabela[indice];
    
    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->proximo;
    }
    return "Desconhecido";
}

/**
 * Libera a memória da tabela hash
 */
void liberarTabelaHash() {
    for (int i = 0; i < TAMANHO_HASH; i++) {
        EntradaHash *atual = tabelaHash.tabela[i];
        while (atual != NULL) {
            EntradaHash *proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
        tabelaHash.tabela[i] = NULL;
    }
    tabelaHash.quantidade = 0;
}

// ==================== FUNÇÕES PARA ÁRVORE DE SALAS ====================

Sala* criarSala(const char *nome, const char *pista) {
    Sala *novaSala = malloc(sizeof(Sala));
    if (!novaSala) return NULL;
    
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * Constrói a mansão com salas fixas
 */
void construirMansao() {
    // Criar salas com pistas
    raiz = criarSala("Hall de Entrada", "Porta principal aberta");
    
    raiz->esquerda = criarSala("Sala de Estar", "Livro rasgado na estante");
    raiz->direita = criarSala("Cozinha", "Mancha de vinho no chão");
    
    raiz->esquerda->esquerda = criarSala("Biblioteca", "Carta queimada na lareira");
    raiz->esquerda->direita = criarSala("Escritorio", "Relógio parado às 21:30");
    
    raiz->direita->esquerda = criarSala("Jardim de Inverno", "Corda quebrada no chão");
    raiz->direita->direita = criarSala("Porão", "Pé de cabra abandonado");
    
    raiz->esquerda->esquerda->esquerda = criarSala("Quarto Principal", "Digital na janela");
    raiz->esquerda->esquerda->direita = criarSala("Banheiro Social", "Papel amassado no lixo");
}

void liberarArvore(Sala *raiz) {
    if (raiz == NULL) return;
    
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    free(raiz);
}

// ==================== FUNÇÕES PARA BST DE PISTAS ====================

NoPista* criarNoPista(const char *pista) {
    NoPista *novoNo = malloc(sizeof(NoPista));
    if (!novoNo) return NULL;
    
    strcpy(novoNo->pista, pista);
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    
    return novoNo;
}

NoPista* inserirPista(NoPista *raiz, const char *pista) {
    if (raiz == NULL) {
        return criarNoPista(pista);
    }
    
    int comparacao = strcmp(pista, raiz->pista);
    
    if (comparacao < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (comparacao > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    
    return raiz;
}

void exibirPistasOrdenadas(NoPista *raiz) {
    if (raiz != NULL) {
        exibirPistasOrdenadas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistasOrdenadas(raiz->direita);
    }
}

void liberarArvorePistas(NoPista *raiz) {
    if (raiz == NULL) return;
    
    liberarArvorePistas(raiz->esquerda);
    liberarArvorePistas(raiz->direita);
    free(raiz);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 1 ====================

void explorarSalasNivel1(Sala *atual) {
    if (atual == NULL) {
        printf("Erro: Sala nao encontrada!\n");
        return;
    }
    
    char opcao;
    
    do {
        printf("\n=== VOCE ESTA NA: %s ===\n", atual->nome);
        
        // Verificar se há caminhos disponíveis
        int temEsquerda = (atual->esquerda != NULL);
        int temDireita = (atual->direita != NULL);
        
        if (!temEsquerda && !temDireita) {
            printf("Este e um comodo sem saida. Fim da exploracao!\n");
            break;
        }
        
        printf("Caminhos disponiveis:\n");
        if (temEsquerda) printf("-> Esquerda: %s\n", atual->esquerda->nome);
        if (temDireita) printf("-> Direita: %s\n", atual->direita->nome);
        
        printf("\nOpcoes: (e) Esquerda, (d) Direita, (s) Sair\n");
        printf("Escolha: ");
        scanf(" %c", &opcao);
        limparBuffer();
        
        opcao = tolower(opcao);
        
        switch (opcao) {
            case 'e':
                if (temEsquerda) {
                    atual = atual->esquerda;
                } else {
                    printf("Nao ha caminho a esquerda!\n");
                }
                break;
            case 'd':
                if (temDireita) {
                    atual = atual->direita;
                } else {
                    printf("Nao ha caminho a direita!\n");
                }
                break;
            case 's':
                printf("Saindo da exploracao...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 's');
}

void exibirMenuNivel1() {
    printf("\n=== DETECTIVE QUEST - NIVEL 1 (NOVATO) ===\n");
    printf("Exploracao basica da mansao\n");
    printf("==========================================\n");
    
    explorarSalasNivel1(raiz);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 2 ====================

void explorarSalasComPistas(Sala *atual) {
    if (atual == NULL) {
        printf("Erro: Sala nao encontrada!\n");
        return;
    }
    
    char opcao;
    
    do {
        printf("\n=== VOCE ESTA NA: %s ===\n", atual->nome);
        
        // Coletar pista se existir
        if (strlen(atual->pista) > 0) {
            printf("PISTA ENCONTRADA: %s\n", atual->pista);
            
            // Adicionar à árvore de pistas
            arvorePistas = inserirPista(arvorePistas, atual->pista);
            
            // Armazenar no array para contagem
            strcpy(pistasEncontradas[pistasColetadas], atual->pista);
            pistasColetadas++;
            
            printf("Pista adicionada ao seu registro!\n");
        }
        
        int temEsquerda = (atual->esquerda != NULL);
        int temDireita = (atual->direita != NULL);
        
        if (!temEsquerda && !temDireita) {
            printf("Este e um comodo sem saida.\n");
            break;
        }
        
        printf("Caminhos disponiveis:\n");
        if (temEsquerda) printf("-> Esquerda: %s\n", atual->esquerda->nome);
        if (temDireita) printf("-> Direita: %s\n", atual->direita->nome);
        
        printf("\nOpcoes: (e) Esquerda, (d) Direita, (s) Sair\n");
        printf("Escolha: ");
        scanf(" %c", &opcao);
        limparBuffer();
        
        opcao = tolower(opcao);
        
        switch (opcao) {
            case 'e':
                if (temEsquerda) {
                    atual = atual->esquerda;
                } else {
                    printf("Nao ha caminho a esquerda!\n");
                }
                break;
            case 'd':
                if (temDireita) {
                    atual = atual->direita;
                } else {
                    printf("Nao ha caminho a direita!\n");
                }
                break;
            case 's':
                printf("Saindo da exploracao...\n");
                
                // Exibir pistas coletadas em ordem alfabética
                if (pistasColetadas > 0) {
                    printf("\n=== PISTAS COLETADAS (em ordem alfabetica) ===\n");
                    exibirPistasOrdenadas(arvorePistas);
                } else {
                    printf("Nenhuma pista foi coletada.\n");
                }
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 's');
}

void exibirMenuNivel2() {
    printf("\n=== DETECTIVE QUEST - NIVEL 2 (AVENTUREIRO) ===\n");
    printf("Exploracao com coleta de pistas\n");
    printf("===============================================\n");
    
    // Reiniciar contadores
    pistasColetadas = 0;
    if (arvorePistas != NULL) {
        liberarArvorePistas(arvorePistas);
        arvorePistas = NULL;
    }
    
    explorarSalasComPistas(raiz);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 3 ====================

int contarPistasPorSuspeito(const char *suspeito) {
    int contador = 0;
    for (int i = 0; i < pistasColetadas; i++) {
        const char *suspeitoPista = encontrarSuspeito(pistasEncontradas[i]);
        if (strcmp(suspeitoPista, suspeito) == 0) {
            contador++;
        }
    }
    return contador;
}

void verificarSuspeitoFinal() {
    if (pistasColetadas == 0) {
        printf("Você não coletou nenhuma pista! Não é possível acusar.\n");
        return;
    }
    
    printf("\n=== FASE DE ACUSACAO ===\n");
    printf("Suspeitos disponiveis:\n");
    for (int i = 0; i < MAX_SUSPEITOS; i++) {
        int pistasSuspeito = contarPistasPorSuspeito(suspeitos[i]);
        printf("%d. %s (%d pistas)\n", i + 1, suspeitos[i], pistasSuspeito);
    }
    
    printf("\nDigite o numero do suspeito que voce acusa: ");
    int escolha;
    scanf("%d", &escolha);
    limparBuffer();
    
    if (escolha < 1 || escolha > MAX_SUSPEITOS) {
        printf("Suspeito invalido!\n");
        return;
    }
    
    const char *suspeitoAcusado = suspeitos[escolha - 1];
    int pistasCorrespondentes = contarPistasPorSuspeito(suspeitoAcusado);
    
    printf("\n=== RESULTADO DA ACUSACAO ===\n");
    printf("Voce acusou: %s\n", suspeitoAcusado);
    printf("Pistas que apontam para %s: %d\n", suspeitoAcusado, pistasCorrespondentes);
    
    if (pistasCorrespondentes >= 2) {
        printf("CONCLUSÃO: A acusacao e convincente! %s pode ser o culpado!\n", suspeitoAcusado);
    } else {
        printf("CONCLUSÃO: Poucas evidencias. A acusacao nao e sustentavel.\n");
    }
}

void explorarSalasComSuspeitos(Sala *atual) {
    if (atual == NULL) {
        printf("Erro: Sala nao encontrada!\n");
        return;
    }
    
    char opcao;
    
    do {
        printf("\n=== VOCE ESTA NA: %s ===\n", atual->nome);
        
        // Coletar pista e mostrar suspeito associado
        if (strlen(atual->pista) > 0) {
            printf("PISTA ENCONTRADA: %s\n", atual->pista);
            
            const char *suspeitoAssociado = encontrarSuspeito(atual->pista);
            printf("SUSPEITO ASSOCIADO: %s\n", suspeitoAssociado);
            
            // Adicionar à árvore de pistas
            arvorePistas = inserirPista(arvorePistas, atual->pista);
            strcpy(pistasEncontradas[pistasColetadas], atual->pista);
            pistasColetadas++;
            
            printf("Pista registrada!\n");
        }
        
        int temEsquerda = (atual->esquerda != NULL);
        int temDireita = (atual->direita != NULL);
        
        if (!temEsquerda && !temDireita) {
            printf("Este e um comodo sem saida.\n");
            break;
        }
        
        printf("Caminhos disponiveis:\n");
        if (temEsquerda) printf("-> Esquerda: %s\n", atual->esquerda->nome);
        if (temDireita) printf("-> Direita: %s\n", atual->direita->nome);
        
        printf("\nOpcoes: (e) Esquerda, (d) Direita, (s) Sair para acusacao\n");
        printf("Escolha: ");
        scanf(" %c", &opcao);
        limparBuffer();
        
        opcao = tolower(opcao);
        
        switch (opcao) {
            case 'e':
                if (temEsquerda) {
                    atual = atual->esquerda;
                } else {
                    printf("Nao ha caminho a esquerda!\n");
                }
                break;
            case 'd':
                if (temDireita) {
                    atual = atual->direita;
                } else {
                    printf("Nao ha caminho a direita!\n");
                }
                break;
            case 's':
                printf("Saindo da exploracao para fase de acusacao...\n");
                
                // Exibir resumo das pistas
                if (pistasColetadas > 0) {
                    printf("\n=== RESUMO DAS PISTAS COLETADAS ===\n");
                    exibirPistasOrdenadas(arvorePistas);
                }
                
                verificarSuspeitoFinal();
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 's');
}

void exibirMenuNivel3() {
    printf("\n=== DETECTIVE QUEST - NIVEL 3 (MESTRE) ===\n");
    printf("Exploracao com analise de suspeitos\n");
    printf("==========================================\n");
    
    // Reiniciar contadores
    pistasColetadas = 0;
    if (arvorePistas != NULL) {
        liberarArvorePistas(arvorePistas);
        arvorePistas = NULL;
    }
    
    explorarSalasComSuspeitos(raiz);
}

// ==================== FUNÇÕES AUXILIARES ====================

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void inicializarSistema() {
    construirMansao();
    inicializarTabelaHash();
}

void liberarRecursos() {
    liberarArvore(raiz);
    liberarArvorePistas(arvorePistas);
    liberarTabelaHash();
}

void exibirMenuPrincipal() {
    int opcao;
    
    inicializarSistema();
    
    do {
        printf("\n=== DETECTIVE QUEST - SISTEMA COMPLETO ===\n");
        printf("==========================================\n");
        printf("1. Nivel 1: Exploracao Basica da Mansao\n");
        printf("2. Nivel 2: Exploracao com Coleta de Pistas\n");
        printf("3. Nivel 3: Sistema Completo com Suspeitos\n");
        printf("4. Sair\n");
        printf("==========================================\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida!\n");
            limparBuffer();
            continue;
        }
        limparBuffer();
        
        switch (opcao) {
            case 1: exibirMenuNivel1(); break;
            case 2: exibirMenuNivel2(); break;
            case 3: exibirMenuNivel3(); break;
            case 4: 
                printf("Encerrando Detective Quest...\n");
                break;
            default: printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 4);
    
    liberarRecursos();
}

int main() {
    printf("Bem-vindo ao Detective Quest!\n");
    printf("Resolva o misterio da mansao usando suas habilidades de detetive.\n");
    printf("================================================================\n");
    
    exibirMenuPrincipal();
    
    return 0;
}
