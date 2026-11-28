#include <stdio.h>
#include <stdlib.h>
#define TAM 10

#include "trabalho2.h"

typedef struct auxiliar {
    int tamanho;
    int *valor;
    int quantidade;
} auxiliar;

auxiliar vetorPrincipal[TAM];

// se posição é um valor válido {entre 1 e 10}
int ehPosicaoValida(int posicao)
{
    if (posicao < 1 || posicao > TAM) {
        return POSICAO_INVALIDA;
    }
    return SUCESSO;
}

/*
Objetivo: criar estrutura auxiliar na posição 'posicao'.
com tamanho 'tamanho'
*/
int criarEstruturaAuxiliar(int posicao, int tamanho)
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor != NULL) {
        return JA_TEM_ESTRUTURA_AUXILIAR;
    }
    if (tamanho < 1) {
        return TAMANHO_INVALIDO;
    }

    int *novo = (int *)malloc((size_t)tamanho * sizeof(int));
    if (novo == NULL) {
        return SEM_ESPACO_DE_MEMORIA;
    }

    vetorPrincipal[posicao - 1].tamanho = tamanho;
    vetorPrincipal[posicao - 1].valor = novo;
    vetorPrincipal[posicao - 1].quantidade = 0;
    return SUCESSO;
}

/*
Objetivo: inserir número 'valor' em estrutura auxiliar da posição 'posicao'
*/
int inserirNumeroEmEstrutura(int posicao, int valor)
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor == NULL) {
        return SEM_ESTRUTURA_AUXILIAR;
    }
    if (vetorPrincipal[posicao - 1].quantidade >= vetorPrincipal[posicao - 1].tamanho) {
        return SEM_ESPACO;
    }

    int idx = vetorPrincipal[posicao - 1].quantidade;
    vetorPrincipal[posicao - 1].valor[idx] = valor;
    vetorPrincipal[posicao - 1].quantidade++;
    return SUCESSO;
}

/*
Objetivo: excluir o número da estrutura auxiliar no final da estrutura.
Obs. Esta é uma exclusão lógica
*/
int excluirNumeroDoFinaldaEstrutura(int posicao)
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor == NULL) {
        return SEM_ESTRUTURA_AUXILIAR;
    }
    if (vetorPrincipal[posicao - 1].quantidade == 0) {
        return ESTRUTURA_AUXILIAR_VAZIA;
    }

    vetorPrincipal[posicao - 1].quantidade--;
    return SUCESSO;
}

/*
Objetivo: excluir o número 'valor' da estrutura auxiliar da posição 'posicao'.
Caso seja excluído, os números posteriores devem ser movidos para as posições anteriores.
Obs. Esta é uma exclusão lógica
*/
int excluirNumeroEspecificoDeEstrutura(int posicao, int valor)
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor == NULL) {
        return SEM_ESTRUTURA_AUXILIAR;
    }
    if (vetorPrincipal[posicao - 1].quantidade == 0) {
        return ESTRUTURA_AUXILIAR_VAZIA;
    }

    int qtd = vetorPrincipal[posicao - 1].quantidade;
    int *vet = vetorPrincipal[posicao - 1].valor;
    int achou = -1;

    for (int i = 0; i < qtd; i++) {
        if (vet[i] == valor) {
            achou = i;
            break;
        }
    }

    if (achou == -1) {
        return NUMERO_INEXISTENTE;
    }

    for (int i = achou; i < qtd - 1; i++) {
        vet[i] = vet[i + 1];
    }

    vetorPrincipal[posicao - 1].quantidade--;
    return SUCESSO;
}

/*
Objetivo: retorna os números da estrutura auxiliar da posição 'posicao (1..10)'.
os números devem ser armazenados em vetorAux
*/
int getDadosEstruturaAuxiliar(int posicao, int vetorAux[])
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor == NULL) {
        return SEM_ESTRUTURA_AUXILIAR;
    }

    int qtd = vetorPrincipal[posicao - 1].quantidade;
    for (int i = 0; i < qtd; i++) {
        vetorAux[i] = vetorPrincipal[posicao - 1].valor[i];
    }

    return SUCESSO;
}

/*
Objetivo: retorna os números ordenados da estrutura auxiliar da posição 'posicao (1..10)'.
os números devem ser armazenados em vetorAux
*/
int getDadosOrdenadosEstruturaAuxiliar(int posicao, int vetorAux[])
{
    int retorno = getDadosEstruturaAuxiliar(posicao, vetorAux);

    if (retorno == SUCESSO) {
        int qtd = vetorPrincipal[posicao - 1].quantidade;
        for (int i = 0; i < qtd - 1; i++) {
            for (int j = i + 1; j < qtd; j++) {
                if (vetorAux[i] > vetorAux[j]) {
                    int aux = vetorAux[i];
                    vetorAux[i] = vetorAux[j];
                    vetorAux[j] = aux;
                }
            }
        }
    }

    return retorno;
}

/*
Objetivo: retorna os números de todas as estruturas auxiliares.
os números devem ser armazenados em vetorAux
*/
int getDadosDeTodasEstruturasAuxiliares(int vetorAux[])
{
    int k = 0;

    for (int i = 0; i < TAM; i++) {
        if (vetorPrincipal[i].valor != NULL) {
            for (int j = 0; j < vetorPrincipal[i].quantidade; j++) {
                vetorAux[k++] = vetorPrincipal[i].valor[j];
            }
        }
    }

    if (k == 0) {
        return TODAS_ESTRUTURAS_AUXILIARES_VAZIAS;
    }

    return SUCESSO;
}

/*
Objetivo: retorna os números ordenados de todas as estruturas auxiliares.
os números devem ser armazenados em vetorAux
*/
int getDadosOrdenadosDeTodasEstruturasAuxiliares(int vetorAux[])
{
    int k = 0;

    for (int i = 0; i < TAM; i++) {
        if (vetorPrincipal[i].valor != NULL) {
            for (int j = 0; j < vetorPrincipal[i].quantidade; j++) {
                vetorAux[k++] = vetorPrincipal[i].valor[j];
            }
        }
    }

    if (k == 0) {
        return TODAS_ESTRUTURAS_AUXILIARES_VAZIAS;
    }

    for (int i = 0; i < k - 1; i++) {
        for (int j = i + 1; j < k; j++) {
            if (vetorAux[i] > vetorAux[j]) {
                int aux = vetorAux[i];
                vetorAux[i] = vetorAux[j];
                vetorAux[j] = aux;
            }
        }
    }

    return SUCESSO;
}

/*
Objetivo: modificar o tamanho da estrutura auxiliar da posição 'posicao'
para o novo tamanho 'novoTamanho' + tamanho atual.
O tamanho resultante deve ser sempre >= 1.
*/
int modificarTamanhoEstruturaAuxiliar(int posicao, int novoTamanho)
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor == NULL) {
        return SEM_ESTRUTURA_AUXILIAR;
    }

    int tamanhoAtual = vetorPrincipal[posicao - 1].tamanho;
    int tamanhoNovo = tamanhoAtual + novoTamanho;

    if (tamanhoNovo < 1) {
        return NOVO_TAMANHO_INVALIDO;
    }

    int *novo = (int *)realloc(vetorPrincipal[posicao - 1].valor, (size_t)tamanhoNovo * sizeof(int));
    if (novo == NULL) {
        return SEM_ESPACO_DE_MEMORIA;
    }

    vetorPrincipal[posicao - 1].valor = novo;
    vetorPrincipal[posicao - 1].tamanho = tamanhoNovo;
    if (vetorPrincipal[posicao - 1].quantidade > tamanhoNovo) {
        vetorPrincipal[posicao - 1].quantidade = tamanhoNovo;
    }

    return SUCESSO;
}

/*
Objetivo: retorna a quantidade de elementos preenchidos da estrutura auxiliar da posição 'posicao'.
*/
int getQuantidadeElementosEstruturaAuxiliar(int posicao)
{
    if (ehPosicaoValida(posicao) == POSICAO_INVALIDA) {
        return POSICAO_INVALIDA;
    }
    if (vetorPrincipal[posicao - 1].valor == NULL) {
        return SEM_ESTRUTURA_AUXILIAR;
    }
    if (vetorPrincipal[posicao - 1].quantidade == 0) {
        return ESTRUTURA_AUXILIAR_VAZIA;
    }

    return vetorPrincipal[posicao - 1].quantidade;
}

/*
Objetivo: montar a lista encadeada com cabeçote com todos os números presentes em todas as estruturas.
*/
No *montarListaEncadeadaComCabecote()
{
    No *inicio = (No *)malloc(sizeof(No));
    if (inicio == NULL) {
        return NULL;
    }

    inicio->prox = NULL;
    No *atual = inicio;

    for (int i = 0; i < TAM; i++) {
        if (vetorPrincipal[i].valor != NULL) {
            for (int j = 0; j < vetorPrincipal[i].quantidade; j++) {
                No *novo = (No *)malloc(sizeof(No));
                if (novo == NULL) {
                    destruirListaEncadeadaComCabecote(&inicio);
                    return NULL;
                }
                novo->conteudo = vetorPrincipal[i].valor[j];
                novo->prox = NULL;
                atual->prox = novo;
                atual = novo;
            }
        }
    }

    if (atual == inicio) {
        free(inicio);
        return NULL;
    }

    return inicio;
}

/*
Objetivo: retorna os números da lista encadeada com cabeçote armazenando em vetorAux.
*/
void getDadosListaEncadeadaComCabecote(No *inicio, int vetorAux[])
{
    if (inicio == NULL) {
        return;
    }

    No *atual = inicio->prox;
    int k = 0;

    while (atual != NULL) {
        vetorAux[k++] = atual->conteudo;
        atual = atual->prox;
    }
}

/*
Objetivo: destruir a lista encadeada com cabeçote a partir de início.
O ponteiro inicio deve ficar com NULL.
*/
void destruirListaEncadeadaComCabecote(No **inicio)
{
    if (inicio == NULL || *inicio == NULL) {
        return;
    }

    No *atual = *inicio;
    while (atual != NULL) {
        No *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    *inicio = NULL;
}

/*
Objetivo: inicializa o programa. deve ser chamado ao início do programa
*/
void inicializar()
{
    for (int i = 0; i < TAM; i++) {
        vetorPrincipal[i].valor = NULL;
        vetorPrincipal[i].tamanho = 0;
        vetorPrincipal[i].quantidade = 0;
    }
}

/*
Objetivo: finaliza o programa. deve ser chamado ao final do programa
para poder liberar todos os espaços de memória das estruturas auxiliares.
*/
void finalizar()
{
    for (int i = 0; i < TAM; i++) {
        if (vetorPrincipal[i].valor != NULL) {
            free(vetorPrincipal[i].valor);
            vetorPrincipal[i].valor = NULL;
        }
        vetorPrincipal[i].tamanho = 0;
        vetorPrincipal[i].quantidade = 0;
    }
}