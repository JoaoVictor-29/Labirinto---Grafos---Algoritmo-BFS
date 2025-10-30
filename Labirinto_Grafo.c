#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// --- PARTE 1: DEFINIÇÃO DA ESTRUTURA DO GRAFO (Lista de Adjacência) ---
// Estrutura de um nó da lista de vizinhos
struct NoAdjacente {
    int destino;           // Vértice de destino
    struct NoAdjacente* proximo; // Próximo vizinho
};

// Estrutura da lista de adjacência (vizinhos de UM vértice)
struct ListaAdjacente {
    struct NoAdjacente* cabeca; // Início da lista
};

// Estrutura do Grafo (o labirinto inteiro)
struct Grafo {
    int totalVertices;     // Número total de vértices
    struct ListaAdjacente* listas; // Array de listas de adjacência
};

// Cria um novo nó da lista de adjacência
struct NoAdjacente* novoNoAdjacente(int destino) {
    struct NoAdjacente* novoNo = (struct NoAdjacente*)malloc(sizeof(struct NoAdjacente));
    novoNo->destino = destino;
    novoNo->proximo = NULL;
    return novoNo;
}

// Cria um grafo com V vértices
struct Grafo* criarGrafo(int V) {
    struct Grafo* grafo = (struct Grafo*)malloc(sizeof(struct Grafo));
    grafo->totalVertices = V;
    grafo->listas = (struct ListaAdjacente*)malloc(V * sizeof(struct ListaAdjacente));
    
    // Inicializa cada lista como vazia
    for (int i = 0; i < V; ++i)
        grafo->listas[i].cabeca = NULL;
    return grafo;
}

// Adiciona uma aresta (conexão) em um grafo NÃO DIRECIONADO
void adicionarAresta(struct Grafo* grafo, int origem, int destino) {
    // De origem para destino
    struct NoAdjacente* novoNo = novoNoAdjacente(destino);
    novoNo->proximo = grafo->listas[origem].cabeca;
    grafo->listas[origem].cabeca = novoNo;

    // De destino para origem (grafo não direcionado)
    novoNo = novoNoAdjacente(origem);
    novoNo->proximo = grafo->listas[destino].cabeca;
    grafo->listas[destino].cabeca = novoNo;
}

// --- PARTE 2: DEFINIÇÃO DA FILA (Fila) ---
// Estrutura de um nó da fila
struct NoFila {
    int valor;             // Número do vértice
    struct NoFila* proximo;
};

// Estrutura da Fila
struct Fila {
    struct NoFila *inicio, *fim; // Ponteiros para início e fim
};

// Cria um novo nó para a fila
struct NoFila* novoNoFila(int valor) {
    struct NoFila* temp = (struct NoFila*)malloc(sizeof(struct NoFila));
    temp->valor = valor;
    temp->proximo = NULL;
    return temp;
}

// Cria uma fila vazia
struct Fila* criarFila() {
    struct Fila* f = (struct Fila*)malloc(sizeof(struct Fila));
    f->inicio = f->fim = NULL;
    return f;
}

// Adiciona um item ao FIM da fila
void enfileirar(struct Fila* f, int valor) {
    struct NoFila* temp = novoNoFila(valor);
    if (f->fim == NULL) {
        f->inicio = f->fim = temp;
        return;
    }
    f->fim->proximo = temp;
    f->fim = temp;
}

// Remove um item do INÍCIO da fila
struct NoFila* desenfileirar(struct Fila* f) {
    if (f->inicio == NULL) return NULL;
    struct NoFila* temp = f->inicio;
    f->inicio = f->inicio->proximo;
    if (f->inicio == NULL) f->fim = NULL;
    return temp;
}

// Verifica se a fila está vazia
bool estaVazia(struct Fila* f) {
    return (f->inicio == NULL);
}

// --- PARTE 3: ALGORITMO BFS (Busca em Largura) ---
void buscaEmLargura(struct Grafo* grafo, int verticeInicial, int verticeFinal) {
    int V = grafo->totalVertices;
    bool* visitado = (bool*)malloc(V * sizeof(bool));
    int* pai = (int*)malloc(V * sizeof(int));

    // Inicializa todos como não visitados e sem pai
    for (int i = 0; i < V; i++) {
        visitado[i] = false;
        pai[i] = -1;
    }

    struct Fila* fila = criarFila();
    visitado[verticeInicial] = true;
    enfileirar(fila, verticeInicial);

    printf("Iniciando Busca em Largura do nó %d para o nó %d...\n", verticeInicial + 1, verticeFinal + 1);

    bool encontrou = false;
    while (!estaVazia(fila)) {
        struct NoFila* no = desenfileirar(fila);
        int verticeAtual = no->valor;
        free(no);

        if (verticeAtual == verticeFinal) {
            encontrou = true;
            break;
        }

        // Explora todos os vizinhos
        struct NoAdjacente* temp = grafo->listas[verticeAtual].cabeca;
        while (temp != NULL) {
            int vizinho = temp->destino;
            if (!visitado[vizinho]) {
                visitado[vizinho] = true;
                pai[vizinho] = verticeAtual;
                enfileirar(fila, vizinho);
            }
            temp = temp->proximo;
        }
    }

    // --- Reconstrução do caminho ---
    if (encontrou) {
        printf("\nCaminho mais curto encontrado!\n");
        printf("Caminho (Nó %d -> Nó %d): ", verticeInicial + 1, verticeFinal + 1);

        int caminho[100];
        int tamanho = 0;
        int atual = verticeFinal;

        while (atual != -1) {
            caminho[tamanho++] = atual + 1;  // +1 para exibir nós de 1 a 17
            atual = pai[atual];
        }

        // Imprime do início ao fim
        for (int i = tamanho - 1; i >= 0; i--) {
            printf("%d", caminho[i]);
            if (i > 0) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("\nNão foi encontrado um caminho do nó %d para o nó %d.\n", verticeInicial + 1, verticeFinal + 1);
    }

    // Libera memória
    free(visitado);
    free(pai);
    free(fila);
}

// --- Função para liberar o grafo ---
void liberarGrafo(struct Grafo* grafo) {
    if (!grafo) return;
    for (int i = 0; i < grafo->totalVertices; i++) {
        struct NoAdjacente* atual = grafo->listas[i].cabeca;
        while (atual != NULL) {
            struct NoAdjacente* temp = atual;
            atual = atual->proximo;
            free(temp);
        }
    }
    free(grafo->listas);
    free(grafo);
}

// --- FUNÇÃO PRINCIPAL ---
int main() {
    int totalVertices = 17;
    struct Grafo* grafo = criarGrafo(totalVertices);

    // Adiciona todas as conexões (arestas)
    adicionarAresta(grafo, 0, 1);   // 1-2
    adicionarAresta(grafo, 0, 6);   // 1-7
    adicionarAresta(grafo, 1, 2);   // 2-3
    adicionarAresta(grafo, 1, 5);   // 2-6
    adicionarAresta(grafo, 1, 6);   // 2-7
    adicionarAresta(grafo, 2, 3);   // 3-4
    adicionarAresta(grafo, 2, 5);   // 3-6
    adicionarAresta(grafo, 2, 8);   // 3-9
    adicionarAresta(grafo, 2, 9);   // 3-10
    adicionarAresta(grafo, 3, 4);   // 4-5
    adicionarAresta(grafo, 3, 9);   // 4-10
    adicionarAresta(grafo, 4, 10);  // 5-11
    adicionarAresta(grafo, 5, 7);   // 6-8
    adicionarAresta(grafo, 5, 8);   // 6-9
    adicionarAresta(grafo, 6, 7);   // 7-8
    adicionarAresta(grafo, 6, 11);  // 7-12
    adicionarAresta(grafo, 7, 8);   // 8-9
    adicionarAresta(grafo, 7, 11);  // 8-12
    adicionarAresta(grafo, 8, 9);   // 9-10
    adicionarAresta(grafo, 8, 13);  // 9-14
    adicionarAresta(grafo, 9, 10);  // 10-11
    adicionarAresta(grafo, 10, 15); // 11-16
    adicionarAresta(grafo, 11, 12); // 12-13
    adicionarAresta(grafo, 12, 13); // 13-14
    adicionarAresta(grafo, 14, 15); // 15-16
    adicionarAresta(grafo, 15, 16); // 16-17

    int inicio = 0;  // Nó 1
    int fim = 16;    // Nó 17

    printf("--- Resolvendo o Labirinto do Grafo ---\n");
    buscaEmLargura(grafo, inicio, fim);

    // Libera toda a memória alocada
    liberarGrafo(grafo);

    return 0;
}
