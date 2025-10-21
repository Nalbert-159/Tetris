#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5  // tamanho fixo da fila

// Estrutura que representa uma peça
typedef struct {
    char nome; // tipo da peça ('I', 'O', 'T', 'L')
    int id;    // identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca pecas[TAM_FILA];
    int frente;
    int tras;
    int quantidade;
} Fila;

// Protótipos das funções
void inicializarFila(Fila *fila);
int filaCheia(Fila *fila);
int filaVazia(Fila *fila);
void enqueue(Fila *fila, Peca novaPeca);
Peca dequeue(Fila *fila);
void exibirFila(Fila *fila);
Peca gerarPeca();

// Função principal
int main() {
    Fila fila;
    int opcao, contadorID = 0;

    srand(time(NULL)); // inicializa o gerador de números aleatórios
    inicializarFila(&fila);

    // Inicializa a fila com 5 peças automáticas
    for (int i = 0; i < TAM_FILA; i++) {
        Peca nova = gerarPeca();
        nova.id = contadorID++;
        enqueue(&fila, nova);
    }

    do {
        printf("\n==============================\n");
        printf("        Fila de Peças\n");
        printf("==============================\n");
        exibirFila(&fila);

        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                if (!filaVazia(&fila)) {
                    Peca jogada = dequeue(&fila);
                    printf("\nPeça jogada: [%c %d]\n", jogada.nome, jogada.id);
                } else {
                    printf("\nA fila está vazia! Nenhuma peça para jogar.\n");
                }
                break;

            case 2:
                if (!filaCheia(&fila)) {
                    Peca nova = gerarPeca();
                    nova.id = contadorID++;
                    enqueue(&fila, nova);
                    printf("\nPeça inserida: [%c %d]\n", nova.nome, nova.id);
                } else {
                    printf("\nA fila está cheia! Não é possível adicionar nova peça.\n");
                }
                break;

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpção inválida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}

// Inicializa a fila
void inicializarFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->quantidade = 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *fila) {
    return fila->quantidade == TAM_FILA;
}

// Verifica se a fila está vazia
int filaVazia(Fila *fila) {
    return fila->quantidade == 0;
}

// Insere uma nova peça no final da fila (enqueue)
void enqueue(Fila *fila, Peca novaPeca) {
    if (filaCheia(fila)) return;

    fila->tras = (fila->tras + 1) % TAM_FILA;
    fila->pecas[fila->tras] = novaPeca;
    fila->quantidade++;
}

// Remove a peça da frente da fila (dequeue)
Peca dequeue(Fila *fila) {
    Peca pecaRemovida = {'?', -1};

    if (filaVazia(fila)) return pecaRemovida;

    pecaRemovida = fila->pecas[fila->frente];
    fila->frente = (fila->frente + 1) % TAM_FILA;
    fila->quantidade--;

    return pecaRemovida;
}

// Exibe todas as peças da fila
void exibirFila(Fila *fila) {
    printf("\nFila de peças:\n");

    if (filaVazia(fila)) {
        printf("[vazia]\n");
        return;
    }

    int indice = fila->frente;
    for (int i = 0; i < fila->quantidade; i++) {
        printf("[%c %d] ", fila->pecas[indice].nome, fila->pecas[indice].id);
        indice = (indice + 1) % TAM_FILA;
    }
    printf("\n");
}

// Gera uma nova peça aleatória
Peca gerarPeca() {
    Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L'};
    nova.nome = tipos[rand() % 4]; // escolhe aleatoriamente um tipo
    nova.id = -1; // o ID será atribuído na função principal
    return nova;
}
