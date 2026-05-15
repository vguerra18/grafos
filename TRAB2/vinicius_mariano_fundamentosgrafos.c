#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Estruturas

struct node {
    char val;
    struct node* next;
};

struct lista {
    struct node* begin;
    struct node* end;
    int size;
};

struct node* criarNo(char val) {
    struct node* node = (struct node*)malloc(sizeof(struct node));
    if (!node) {
        fprintf(stderr, "Erro ao alocar memória para nó.\n");
        exit(EXIT_FAILURE);
    }
    node->val = val;
    node->next = NULL;
    return node;
}

struct lista* criarLista() {
    struct lista* lista = (struct lista*)malloc(sizeof(struct lista));
    if (!lista) {
        fprintf(stderr, "Erro ao alocar memória para lista.\n");
        exit(EXIT_FAILURE);
    }
    lista->begin = NULL;
    lista->end = NULL;
    lista->size = 0;
    return lista;
}
bool jaVisitadoNoCiclo(char* caminho, int tamanho, char vertice);

bool is_Empty(const struct lista* lista) {
    return lista->size == 0 || lista->begin == NULL;
}

void inserir(struct lista* lista, char val) {
    struct node* novo = criarNo(val);
    if (is_Empty(lista)) {
        lista->begin = lista->end = novo;
    } else {
        lista->end->next = novo;
        lista->end = novo;
    }
    lista->size++;
}

void liberarLista(struct lista* lista) {
    struct node* atual = lista->begin;
    while (atual != NULL) {
        struct node* temp = atual;
        atual = atual->next;
        free(temp);
    }
    free(lista);
}

void imprimirLista(const struct lista* lista) {
    struct node* atual = lista->begin;
    while (atual != NULL) {
        printf("%c -> ", atual->val);
        atual = atual->next;
    }
    printf("NULL\n");
}

void adicionarAresta(struct lista** grafo, char origem, char destino) {
    inserir(grafo[origem - 'a'], destino);
    inserir(grafo[destino - 'a'], origem); // Grafo não direcionado
}

void lerArquivoDOT(struct lista** grafo, const char* nomeArquivo) {
    FILE* arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        exit(EXIT_FAILURE);
    }

    char linha[100];
    while (fgets(linha, sizeof(linha), arquivo)) {
        char origem, destino;
        if (sscanf(linha, " %c -- %c ;", &origem, &destino) == 2) {
            adicionarAresta(grafo, origem, destino);
        }
    }

    fclose(arquivo);
}

void liberarGrafo(struct lista** grafo, int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        liberarLista(grafo[i]);
    }
    free(grafo);
}

//Funções requisitadas
//1. verificarConexao()
// 2. possuiLoops()
// 3. possuiArestasParalelas()
// 4. calcularGraus()
// 5. exibirGrauMinMax()
// 6. calcularOrdem()
// 7. verificarGrafoSimples()
// 8. verificarMultigrafo()
// 9. verificarGrafoCompleto()
// 10. verificarGrafoRegular()
// 11. gerarPasseios()
// 12. gerarTrilhas()
// 13. encontrarCircuitos()
// 14. encontrarTodosCaminhos()
// 15. encontrarTodosCiclos()

// Função auxiliar para explorar o grafo usando DFS
void explorarDFS(struct lista** adjacencias, int vertice, bool* visitado, int numVertices) {
    visitado[vertice] = true;
    struct node* atual = adjacencias[vertice]->begin;
    while (atual != NULL) {
        int vizinho = atual->val - 'a';
        if (!visitado[vizinho]) {
            explorarDFS(adjacencias, vizinho, visitado, numVertices);
        }
        atual = atual->next;
    }
}

// Função 1: Verificar se o grafo é conexo
void verificarConexao(struct lista** adjacencias, int numVertices) {
    bool* visitado = (bool*)malloc(numVertices * sizeof(bool));
    for (int i = 0; i < numVertices; i++) visitado[i] = false;

    int inicio = -1;
    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(adjacencias[i])) {
            inicio = i;
            break;
        }
    }

    if (inicio == -1) {
        printf("O grafo é trivialmente conexo.\n");
        free(visitado);
        return;
    }

    explorarDFS(adjacencias, inicio, visitado, numVertices);

    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(adjacencias[i]) && !visitado[i]) {
            printf("O grafo não é conexo.\n");
            free(visitado);
            return;
        }
    }

    printf("O grafo é conexo.\n");
    free(visitado);
}
// Função 2: Verificar se o grafo possui loops
bool possuiLoops(struct lista** adjacencias, int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        struct node* atual = adjacencias[i]->begin;
        while (atual != NULL) {
            if (atual->val == 'a' + i) {
                return true;
            }
            atual = atual->next;
        }
    }
    return false;
}

// Função 3: Verificar arestas paralelas
bool possuiArestasParalelas(struct lista** adjacencias, int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        struct node* atual = adjacencias[i]->begin;
        while (atual != NULL) {
            int destino = atual->val - 'a';
            struct node* seguinte = atual->next;
            while (seguinte != NULL) {
                if (seguinte->val == atual->val) {
                    return true;
                }
                seguinte = seguinte->next;
            }
            atual = atual->next;
        }
    }
    return false;
}

// Função 4: Calcular o grau de cada vértice
void calcularGraus(struct lista** adjacencias, int* graus, int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        graus[i] = 0;
        struct node* atual = adjacencias[i]->begin;
        while (atual != NULL) {
            graus[i]++;
            atual = atual->next;
        }
    }
}

// Função 5: Grau mínimo e máximo do grafo
void exibirGrauMinMax(struct lista** adjacencias, int numVertices) {
    int minGrau = numVertices, maxGrau = 0;
    int graus[numVertices];

    // Calcular o grau de cada vértice
    for (int i = 0; i < numVertices; i++) {
        graus[i] = 0;
        struct node* atual = adjacencias[i]->begin;
        while (atual != NULL) {
            graus[i]++;
            atual = atual->next;
        }
        if (graus[i] < minGrau) minGrau = graus[i];
        if (graus[i] > maxGrau) maxGrau = graus[i];
    }

    // Exibir resultados
    printf("Grau mínimo: %d, vértices com este grau: ", minGrau);
    for (int i = 0; i < numVertices; i++) {
        if (graus[i] == minGrau) {
            printf("%c ", 'a' + i);
        }
    }
    printf("\n");

    printf("Grau máximo: %d, vértices com este grau: ", maxGrau);
    for (int i = 0; i < numVertices; i++) {
        if (graus[i] == maxGrau) {
            printf("%c ", 'a' + i);
        }
    }
    printf("\n");
}

// Função 6: Calcular a ordem do grafo
int calcularOrdem(struct lista** adjacencias, int numVertices) {
    int ordem = 0;
    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(adjacencias[i])) {
            ordem++;
        }
    }
    return ordem;
}

// Função 7: Verificar se o grafo é simples
bool verificarGrafoSimples(struct lista** adjacencias, int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        struct node* atual = adjacencias[i]->begin;
        while (atual != NULL) {
            if (atual->val == 'a' + i) {
                return false;
            }
            struct node* seguinte = atual->next;
            while (seguinte != NULL) {
                if (seguinte->val == atual->val) {
                    return false;
                }
                seguinte = seguinte->next;
            }
            atual = atual->next;
        }
    }
    return true;
}

// Função 8: Verificar se o grafo é multigrafo
bool verificarMultigrafo(struct lista** adjacencias, int numVertices) {
    return possuiArestasParalelas(adjacencias, numVertices);
}

// Função 9: Verificar se o grafo é completo
bool verificarGrafoCompleto(struct lista** adjacencias, int numVertices) {
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            if (i != j) {
                bool possuiAresta = false;
                struct node* atual = adjacencias[i]->begin;
                while (atual != NULL) {
                    if (atual->val == 'a' + j) {
                        possuiAresta = true;
                        break;
                    }
                    atual = atual->next;
                }
                if (!possuiAresta) {
                    return false;
                }
            }
        }
    }
    return true;
}

// Função 10: Verificar se o grafo é regular
bool verificarGrafoRegular(struct lista** adjacencias, int numVertices) {
    int grauPadrao = -1;
    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(adjacencias[i])) {
            int grau = 0;
            struct node* atual = adjacencias[i]->begin;
            while (atual != NULL) {
                grau++;
                atual = atual->next;
            }
            if (grauPadrao == -1) {
                grauPadrao = grau;
            } else if (grauPadrao != grau) {
                return false;
            }
        }
    }
    return true;
}

// Função 11: Imprimir todos os passeios possíveis
void gerarPasseios(struct lista** adjacencias, char atual, bool* visitado, char* caminho, int pos, int numVertices) {
    visitado[atual - 'a'] = true;
    caminho[pos++] = atual;

    struct node* vizinho = adjacencias[atual - 'a']->begin;
    while (vizinho != NULL) {
        char proxVertice = vizinho->val;
        if (!visitado[proxVertice - 'a']) {
            gerarPasseios(adjacencias, proxVertice, visitado, caminho, pos, numVertices);
        }
        vizinho = vizinho->next;
    }

    caminho[--pos] = '\0';
    visitado[atual - 'a'] = false;
}

// Função 12: Imprimir todas as trilhas possíveis
void gerarTrilhas(struct lista** adjacencias, char atual, bool* visitado, char* caminho, int pos, int numVertices) {
    visitado[atual - 'a'] = true;
    caminho[pos++] = atual;

    struct node* vizinho = adjacencias[atual - 'a']->begin;
    while (vizinho != NULL) {
        char proxVertice = vizinho->val;
        if (!visitado[proxVertice - 'a']) {
            gerarTrilhas(adjacencias, proxVertice, visitado, caminho, pos, numVertices);
        }
        vizinho = vizinho->next;
    }

    caminho[--pos] = '\0';
    visitado[atual - 'a'] = false;
}

// Função 13: Imprimir todos os circuitos possíveis
void encontrarCircuitos(struct lista** adjacencias, char inicio, char atual, char* caminho, int tamanho) {
    caminho[tamanho++] = atual;

    struct node* vizinho = adjacencias[atual - 'a']->begin;
    while (vizinho != NULL) {
        char proxVertice = vizinho->val;

        if (proxVertice == inicio && tamanho > 2) {
            printf("Circuito encontrado: ");
            for (int i = 0; i < tamanho; i++) {
                printf("%c -> ", caminho[i]);
            }
            printf("%c\n", inicio);
        } else if (!jaVisitadoNoCiclo(caminho, tamanho, proxVertice)) {
            encontrarCircuitos(adjacencias, inicio, proxVertice, caminho, tamanho);
        }

        vizinho = vizinho->next;
    }
}

// Função 14: Imprimir todos os caminhos entre dois vértices
void encontrarTodosCaminhos(struct lista** adjacencias, char inicio, char destino, bool* visitado, char* caminho, int pos) {
    visitado[inicio - 'a'] = true;
    caminho[pos++] = inicio;

    if (inicio == destino) {
        for (int i = 0; i < pos; i++) {
            printf("%c -> ", caminho[i]);
        }
        printf("\n");
    } else {
        struct node* vizinho = adjacencias[inicio - 'a']->begin;
        while (vizinho != NULL) {
            char proxVertice = vizinho->val;
            if (!visitado[proxVertice - 'a']) {
                encontrarTodosCaminhos(adjacencias, proxVertice, destino, visitado, caminho, pos);
            }
            vizinho = vizinho->next;
        }
    }

    caminho[--pos] = '\0';
    visitado[inicio - 'a'] = false;
}
//Função 15: Função auxiliar para verificar se um vértice já faz parte do ciclo
// Função auxiliar para verificar se um vértice já faz parte do ciclo
bool jaVisitadoNoCiclo(char* caminho, int tamanho, char vertice) {
    for (int i = 0; i < tamanho; i++) {
        if (caminho[i] == vertice) {
            return true;
        }
    }
    return false;
}

// Função recursiva para encontrar todos os ciclos
void encontrarCiclosRec(struct lista** lista, char inicio, char atual, char* caminho, int tamanho) {
    caminho[tamanho] = atual; // Adiciona o vértice atual ao caminho
    tamanho++;

    struct node* vizinho = lista[atual - 'a']->begin;
    while (vizinho != NULL) {
        char proxVertice = vizinho->val;

        if (proxVertice == inicio && tamanho > 2) {
            // Encontrou um ciclo, imprime-o
            printf("Ciclo encontrado: ");
            for (int i = 0; i < tamanho; i++) {
                printf("%c -> ", caminho[i]);
            }
            printf("%c\n", inicio);
        } else if (!jaVisitadoNoCiclo(caminho, tamanho, proxVertice)) {
            // Continua a busca para o próximo vértice se não foi visitado
            encontrarCiclosRec(lista, inicio, proxVertice, caminho, tamanho);
        }

        vizinho = vizinho->next;
    }
}

// Função principal para encontrar todos os ciclos em um grafo
void encontrarTodosCiclos(struct lista** lista, int numVertices) {
    char* caminho = (char*)malloc(numVertices * sizeof(char));

    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(lista[i])) {
            memset(caminho, 0, numVertices * sizeof(char)); // Limpa o caminho
            encontrarCiclosRec(lista, 'a' + i, 'a' + i, caminho, 0);
        }
    }

    free(caminho);
}
//----------------------------------- Main -----------------------------------
int main() {
    const int numVertices = 26; // Assumindo até 26 vértices ('a' a 'z')
    struct lista** grafo = (struct lista**)malloc(numVertices * sizeof(struct lista*));

    for (int i = 0; i < numVertices; i++) {
        grafo[i] = criarLista();
    }

    // Ler o grafo do arquivo
    lerArquivoDOT(grafo, "grafo.dot");

    // Imprimir a lista de adjacência do grafo
    printf("Lista de Adjacência do Grafo:\n");
    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(grafo[i])) {
            printf("%c: ", 'a' + i);
            imprimirLista(grafo[i]);
        }
    }

    // 1) Verificar se o grafo é conexo
    printf("\n1) O grafo é %s\n", verificarGrafoCompleto(grafo, numVertices) ? "conexo" : "não conexo");

    // 2) Verificar se o grafo possui loops
    printf("\n2) O grafo %s loops\n", possuiLoops(grafo, numVertices) ? "tem" : "não tem");

    // 3) Verificar se o grafo possui arestas paralelas
    printf("\n3) O grafo %s arestas paralelas\n", possuiArestasParalelas(grafo, numVertices) ? "tem" : "não tem");

    // 4) Calcular o grau de cada vértice
    printf("\n4) Graus dos vértices:\n");
    int graus[numVertices];
    calcularGraus(grafo, graus, numVertices);
    for (int i = 0; i < numVertices; i++) {
        if (!is_Empty(grafo[i])) {
            printf("Vértice %c: Grau %d\n", 'a' + i, graus[i]);
        }
    }

    // 5) Grau mínimo e máximo
    printf("\n5) Graus mínimo e máximo:\n");
    exibirGrauMinMax(grafo, numVertices);

    // 6) Calcular a ordem do grafo
    printf("\n6) A ordem do grafo é: %d\n", calcularOrdem(grafo, numVertices));

    // 7) Verificar se o grafo é simples
    printf("\n7) O grafo é %s\n", verificarGrafoSimples(grafo, numVertices) ? "simples" : "não simples");

    // 8) Verificar se é um multigrafo
    printf("\n8) O grafo é %s\n", verificarMultigrafo(grafo, numVertices) ? "um multigrafo" : "não é um multigrafo");

    // 9) Verificar se é um grafo completo
    printf("\n9) O grafo é %s\n", verificarGrafoCompleto(grafo, numVertices) ? "completo" : "não completo");

    // 10) Verificar se é regular
    printf("\n10) O grafo é %s\n", verificarGrafoRegular(grafo, numVertices) ? "regular" : "não regular");

    // 11) Imprimir todos os passeios
    printf("\n11) Passeios no grafo:\n");
    char caminhoPasseio[numVertices];
    bool visitadoPasseio[numVertices];
    for (int i = 0; i < numVertices; i++) visitadoPasseio[i] = false;
    gerarPasseios(grafo, 'a', visitadoPasseio, caminhoPasseio, 0, numVertices);

    // 12) Imprimir todas as trilhas
    printf("\n12) Trilhas no grafo:\n");
    char caminhoTrilha[numVertices];
    bool visitadoTrilha[numVertices];
    for (int i = 0; i < numVertices; i++) visitadoTrilha[i] = false;
    gerarTrilhas(grafo, 'a', visitadoTrilha, caminhoTrilha, 0, numVertices);

    // 13) Imprimir todos os circuitos
    printf("\n13) Circuitos no grafo:\n");
    char caminhoCircuito[numVertices];
    encontrarCircuitos(grafo, 'a', 'a', caminhoCircuito, 0);

    // 14) Imprimir todos os caminhos possíveis
    printf("\n14) Caminhos entre dois vértices:\n");
    char caminhoCaminho[numVertices];
    bool visitadoCaminho[numVertices];
    for (int i = 0; i < numVertices; i++) visitadoCaminho[i] = false;
    encontrarTodosCaminhos(grafo, 'a', 'c', visitadoCaminho, caminhoCaminho, 0);

    // 15) Imprimir todos os ciclos possíveis
    printf("\n15) Ciclos no grafo:\n");
    encontrarTodosCiclos(grafo, numVertices);

    // Liberar memória
    liberarGrafo(grafo, numVertices);

    return 0;
}
