#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Relacao {
    char identificador;
    struct Relacao *proximo;
};

struct NoLista {
    char identificador;
    int total_relacoes;
    int nivel_infeccao;
    int maior_probabilidade;
    struct NoLista *proximo_no;
    struct Relacao **relacoes;
};

struct GrafoEpidemia {
    struct NoLista **nos;
    int total_nos;
};

struct Relacao *criar_relacao(char identificador) {
    struct Relacao *nova_relacao = (struct Relacao *)malloc(sizeof(struct Relacao));
    if (nova_relacao == NULL) {
        printf("Erro ao alocar memoria para relacao.\n");
        exit(1);
    }
    nova_relacao->identificador = identificador;
    nova_relacao->proximo = NULL;
    return nova_relacao;
}

void adicionar_relacao(struct NoLista *no, char identificador) {
    struct Relacao *nova_relacao = criar_relacao(identificador);
    no->relacoes = (struct Relacao **)realloc(no->relacoes, sizeof(struct Relacao *) * (no->total_relacoes + 1));
    if (no->relacoes == NULL) {
        printf("Erro ao realocar memoria para relacoes.\n");
        exit(1);
    }
    no->relacoes[no->total_relacoes] = nova_relacao;
    no->total_relacoes++;
}

int calcular_probabilidade(int nivel1, int nivel2) {
    // Caso de nível 1 sem máscara e destino sem risco
    if (nivel1 == 0) {
        if (nivel2 == 0 || nivel2 == 1) {
            return 0;
        } else if (nivel2 == 2) {
            return 50;
        } else if (nivel2 == 3) {
            return 100;
        }
    } else if (nivel1 == 1) {
        if (nivel2 == 0 || nivel2 == 1) {
            return 0;
        } else if (nivel2 == 2) {
            return 25;
        } else if (nivel2 == 3) {
            return 50;
        }
    }
    
    // Caso padrão para níveis 2 ou 3
    return 100;
}

struct NoLista *criar_no(char identificador, int nivel_infeccao) {
    struct NoLista *novo_no = (struct NoLista *)malloc(sizeof(struct NoLista));
    if (novo_no == NULL) {
        printf("Erro ao alocar memoria para no.\n");
        exit(1);
    }
    novo_no->identificador = identificador;
    novo_no->total_relacoes = 0;
    novo_no->nivel_infeccao = nivel_infeccao;
    novo_no->maior_probabilidade = calcular_probabilidade(nivel_infeccao, nivel_infeccao);
    novo_no->proximo_no = NULL;
    novo_no->relacoes = NULL;
    return novo_no;
}

struct GrafoEpidemia *criar_grafo() {
    struct GrafoEpidemia *grafo = (struct GrafoEpidemia *)malloc(sizeof(struct GrafoEpidemia));
    if (grafo == NULL) {
        printf("Erro ao alocar memoria para grafo.\n");
        exit(1);
    }
    grafo->nos = NULL;
    grafo->total_nos = 0;
    return grafo;
}

void adicionar_no_grafo(struct GrafoEpidemia *grafo, struct NoLista *no) {
    grafo->nos = (struct NoLista **)realloc(grafo->nos, sizeof(struct NoLista *) * (grafo->total_nos + 1));
    if (grafo->nos == NULL) {
        printf("Erro ao realocar memoria para grafo.\n");
        exit(1);
    }
    grafo->nos[grafo->total_nos] = no;
    grafo->total_nos++;
}

struct NoLista *buscar_no(struct GrafoEpidemia *grafo, char identificador) {
    for (int i = 0; i < grafo->total_nos; i++) {
        if (grafo->nos[i]->identificador == identificador) {
            return grafo->nos[i];
        }
    }
    return NULL;
}

void calcular_maior_probabilidade(struct GrafoEpidemia *grafo) {
    // Limpa as probabilidades antes de começar o cálculo
    for (int i = 0; i < grafo->total_nos; i++) {
        grafo->nos[i]->maior_probabilidade = 0; // Resetar para evitar valores acumulados indevidos
    }

    // Primeira fase: calcular probabilidades diretas
    for (int i = 0; i < grafo->total_nos; i++) {
        struct NoLista *no = grafo->nos[i];
        for (int j = 0; j < no->total_relacoes; j++) {
            struct Relacao *relacao = no->relacoes[j];
            struct NoLista *rel_no = buscar_no(grafo, relacao->identificador);
            if (rel_no != NULL) {
                int prob = calcular_probabilidade(no->nivel_infeccao, rel_no->nivel_infeccao);
                if (prob > rel_no->maior_probabilidade) {
                    rel_no->maior_probabilidade = prob;
                }
            }
        }
    }

    // Segunda fase: ajustar probabilidades acumulando efeitos indiretos
    for (int i = 0; i < grafo->total_nos; i++) {
        struct NoLista *no = grafo->nos[i];
        for (int j = 0; j < no->total_relacoes; j++) {
            struct Relacao *relacao = no->relacoes[j];
            struct NoLista *rel_no = buscar_no(grafo, relacao->identificador);
            if (rel_no != NULL) {
                int prob = calcular_probabilidade(rel_no->nivel_infeccao, no->nivel_infeccao);
                if (prob > no->maior_probabilidade) {
                    no->maior_probabilidade = prob;
                }
            }
        }
    }
}

void salvar_probabilidades(struct GrafoEpidemia *grafo, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita.\n");
        return;
    }

    for (int i = 0; i < grafo->total_nos; i++) {
        struct NoLista *no = grafo->nos[i];
        for (int j = 0; j < no->total_relacoes; j++) {
            struct Relacao *relacao = no->relacoes[j];
            struct NoLista *rel_no = buscar_no(grafo, relacao->identificador);
            if (rel_no != NULL) {
                fprintf(arquivo,"%c -> %c: %d%%\n", no->identificador, rel_no->identificador, calcular_probabilidade(no->nivel_infeccao, rel_no->nivel_infeccao));
            }
        }
    }
    fclose(arquivo);
}

void salvar_tempo(char *buffer, size_t tamanho) {
    time_t tempo_atual;
    struct tm *info_tempo;
    time(&tempo_atual);
    info_tempo = localtime(&tempo_atual);
    strftime(buffer, tamanho, "%Y%m%d%H%M%S%z", info_tempo);
}

void salvar_grau_infeccao(struct GrafoEpidemia *grafo, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita.\n");
        return;
    }

    for (int i = 0; i < grafo->total_nos; i++) {
        struct NoLista *no = grafo->nos[i];
        fprintf(arquivo, "%c:%d%%\n", no->identificador, no->maior_probabilidade);
    }

    fclose(arquivo);
}

void ler_csv(struct GrafoEpidemia *grafo, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo CSV.\n");
        return;
    }

    char linha[100];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char id1, id2;
        int nivel1, nivel2;
        if (sscanf(linha, "%c,%d,%c,%d", &id1, &nivel1, &id2, &nivel2) == 4) {
            struct NoLista *no1 = buscar_no(grafo, id1);
            if (no1 == NULL) {
                no1 = criar_no(id1, nivel1);
                adicionar_no_grafo(grafo, no1);
            }

            struct NoLista *no2 = buscar_no(grafo, id2);
            if (no2 == NULL) {
                no2 = criar_no(id2, nivel2);
                adicionar_no_grafo(grafo, no2);
            }

            adicionar_relacao(no1, id2);
        }
    }

    fclose(arquivo);
}

void liberar_grafo(struct GrafoEpidemia *grafo) {
    for (int i = 0; i < grafo->total_nos; i++) {
        struct NoLista *no = grafo->nos[i];
        for (int j = 0; j < no->total_relacoes; j++) {
            free(no->relacoes[j]);
        }
        free(no->relacoes);
        free(no);
    }
    free(grafo->nos);
    free(grafo);
}
void processar_grafo(struct GrafoEpidemia *grafo, const char *arquivo_entrada, const char *prefixo_saida) {
    ler_csv(grafo, arquivo_entrada);
    calcular_maior_probabilidade(grafo);

    char buffer_tempo[40];
    salvar_tempo(buffer_tempo, sizeof(buffer_tempo));

    char nome_arquivo_saida1[100];
    snprintf(nome_arquivo_saida1, sizeof(nome_arquivo_saida1), "%s.1por1.saida.%s", prefixo_saida, buffer_tempo);
    salvar_probabilidades(grafo, nome_arquivo_saida1);

    char nome_arquivo_saida2[100];
    snprintf(nome_arquivo_saida2, sizeof(nome_arquivo_saida2), "%s.maior.saida.%s", prefixo_saida, buffer_tempo);
    salvar_grau_infeccao(grafo, nome_arquivo_saida2);
}

int main() {
    struct GrafoEpidemia *grafo = criar_grafo();
    processar_grafo(grafo, "t1_b1_listaadjacencia_epidemia.csv", "vinicius_mariano_t1_b1_listaadjacencia_epidemia");
    liberar_grafo(grafo);
    return 0;
}