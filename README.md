# GRAFOS

Projeto de análise e implementação de grafos, organizado em dois trabalhos principais do curso.

## Estrutura do repositório

- `TRAB1/`
  - `vinicius_mariano_t1_b1_listaadjacencia_epidemia.c` - código em C para manipulação de grafos em lista de adjacência e simulação de epidemia.
  - `makefile` - compila e executa automaticamente o programa principal.
  - `t1_b1_listaadjacencia_epidemia.csv` - arquivo de dados usado como entrada no trabalho.
  - arquivos de saída gerados pelo programa (`*.saida.*`).

- `TRAB2/`
  - `vinicius_mariano_fundamentosgrafos.c` - código em C para exploração de fundamentos de grafos.
  - `grafo.dot` - grafo em formato DOT para visualização.
  - `FundamentosGrafos.pdf` - documento com anotações ou relatório do trabalho.

## Descrição dos trabalhos

### TRAB1
Implementação em C de grafos usando lista de adjacência. O programa principal deve carregar um grafo a partir de um arquivo ou entrada definida, processar as conexões e executar uma simulação de epidemia.

### TRAB2
Estudo de fundamentos básicos de grafos em C, acompanhado de um grafo em formato DOT para análise e visualização.

## Como compilar e executar

### TRAB1
No diretório `TRAB1/`:

```bash
cd "TRAB1"
make
```

Isso compila `vinicius_mariano_t1_b1_listaadjacencia_epidemia` e executa o programa.

### TRAB2
Compilação manual do arquivo C:

```bash
cd "TRAB2"
gcc -Wall -Wextra -std=gnu11 -o vinicius_mariano_fundamentosgrafos vinicius_mariano_fundamentosgrafos.c
./vinicius_mariano_fundamentosgrafos
```

## Observações

- Ajuste as entradas e caminhos conforme necessário para executar com arquivos de dados diferentes.
- Caso queira visualizar `grafo.dot`, utilize ferramentas como o Graphviz:

```bash
dot -Tpng TRAB2/grafo.dot -o TRAB2/grafo.png
```

## Contato

Para dúvidas ou melhorias, edite o repositório adicionando descrições mais detalhadas das funcionalidades e exemplos de uso.
