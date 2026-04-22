/*
 * BST — Catalogo de Biblioteca
 * Autor: Luiz Tiago Wilcke
 * Cenario: Arvore Binaria de Busca para gerenciar catalogo de livros.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char isbn[20];
    char titulo[60];
    char autor[40];
    struct No *esq, *dir;
} No;

No *criar_no(const char *isbn, const char *titulo, const char *autor) {
    No *n = (No *)malloc(sizeof(No));
    strcpy(n->isbn, isbn);
    strcpy(n->titulo, titulo);
    strcpy(n->autor, autor);
    n->esq = n->dir = NULL;
    return n;
}

No *inserir(No *raiz, const char *isbn, const char *titulo, const char *autor) {
    if (!raiz) return criar_no(isbn, titulo, autor);
    int cmp = strcmp(isbn, raiz->isbn);
    if (cmp < 0) raiz->esq = inserir(raiz->esq, isbn, titulo, autor);
    else if (cmp > 0) raiz->dir = inserir(raiz->dir, isbn, titulo, autor);
    return raiz;
}

No *buscar(No *raiz, const char *isbn) {
    if (!raiz) return NULL;
    int cmp = strcmp(isbn, raiz->isbn);
    if (cmp == 0) return raiz;
    if (cmp < 0) return buscar(raiz->esq, isbn);
    return buscar(raiz->dir, isbn);
}

No *minimo(No *raiz) {
    while (raiz->esq) raiz = raiz->esq;
    return raiz;
}

No *remover(No *raiz, const char *isbn) {
    if (!raiz) return NULL;
    int cmp = strcmp(isbn, raiz->isbn);
    if (cmp < 0) raiz->esq = remover(raiz->esq, isbn);
    else if (cmp > 0) raiz->dir = remover(raiz->dir, isbn);
    else {
        if (!raiz->esq) { No *t = raiz->dir; free(raiz); return t; }
        if (!raiz->dir) { No *t = raiz->esq; free(raiz); return t; }
        No *suc = minimo(raiz->dir);
        strcpy(raiz->isbn, suc->isbn);
        strcpy(raiz->titulo, suc->titulo);
        strcpy(raiz->autor, suc->autor);
        raiz->dir = remover(raiz->dir, suc->isbn);
    }
    return raiz;
}

void em_ordem(No *raiz) {
    if (!raiz) return;
    em_ordem(raiz->esq);
    printf("  %-18s | %-30s | %s\n", raiz->isbn, raiz->titulo, raiz->autor);
    em_ordem(raiz->dir);
}

void liberar(No *raiz) {
    if (!raiz) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
}

int main(void) {
    No *catalogo = NULL;

    printf("=== CATALOGO DE BIBLIOTECA — BST ===\n\n");

    catalogo = inserir(catalogo, "978-85-7522-855", "Algoritmos", "Thomas Cormen");
    catalogo = inserir(catalogo, "978-85-7522-438", "Estruturas de Dados", "Goodrich");
    catalogo = inserir(catalogo, "978-85-352-7801", "Redes", "Tanenbaum");
    catalogo = inserir(catalogo, "978-85-7608-624", "Calculo Vol 1", "Stewart");
    catalogo = inserir(catalogo, "978-85-216-2627", "Fisica Vol 1", "Halliday");
    catalogo = inserir(catalogo, "978-85-352-8555", "Algebra Linear", "Strang");

    printf("Catalogo em ordem:\n");
    em_ordem(catalogo);

    printf("\nBusca por ISBN '978-85-7522-855':\n");
    No *r = buscar(catalogo, "978-85-7522-855");
    if (r) printf("  Encontrado: %s - %s\n", r->titulo, r->autor);
    else printf("  Nao encontrado.\n");

    printf("\nRemovendo '978-85-352-7801'...\n");
    catalogo = remover(catalogo, "978-85-352-7801");
    printf("Catalogo atualizado:\n");
    em_ordem(catalogo);

    liberar(catalogo);
    return 0;
}
