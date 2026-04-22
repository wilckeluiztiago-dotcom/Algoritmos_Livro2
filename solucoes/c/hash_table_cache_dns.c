/*
 * Tabela Hash — Cache DNS
 * Autor: Luiz Tiago Wilcke
 * Cenario: Cache DNS com encadeamento e funcao hash DJB2.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TABELA 16

typedef struct Entrada {
    char dominio[64];
    char ip[20];
    struct Entrada *prox;
} Entrada;

typedef struct {
    Entrada *tabela[TAM_TABELA];
    int tamanho;
    int hits, misses;
} CacheDNS;

unsigned long djb2(const char *str) {
    unsigned long h = 5381;
    int c;
    while ((c = *str++))
        h = ((h << 5) + h) + c;
    return h;
}

void cache_init(CacheDNS *c) {
    memset(c, 0, sizeof(CacheDNS));
}

void cache_inserir(CacheDNS *c, const char *dom, const char *ip) {
    unsigned long idx = djb2(dom) % TAM_TABELA;
    Entrada *e = c->tabela[idx];
    while (e) {
        if (strcmp(e->dominio, dom) == 0) {
            strcpy(e->ip, ip);
            return;
        }
        e = e->prox;
    }
    Entrada *nova = (Entrada *)malloc(sizeof(Entrada));
    strcpy(nova->dominio, dom);
    strcpy(nova->ip, ip);
    nova->prox = c->tabela[idx];
    c->tabela[idx] = nova;
    c->tamanho++;
}

const char *cache_buscar(CacheDNS *c, const char *dom) {
    unsigned long idx = djb2(dom) % TAM_TABELA;
    Entrada *e = c->tabela[idx];
    while (e) {
        if (strcmp(e->dominio, dom) == 0) {
            c->hits++;
            return e->ip;
        }
        e = e->prox;
    }
    c->misses++;
    return NULL;
}

void cache_liberar(CacheDNS *c) {
    for (int i = 0; i < TAM_TABELA; i++) {
        Entrada *e = c->tabela[i];
        while (e) {
            Entrada *t = e;
            e = e->prox;
            free(t);
        }
    }
}

int main(void) {
    CacheDNS cache;
    cache_init(&cache);

    printf("=== CACHE DNS — Tabela Hash ===\n\n");

    cache_inserir(&cache, "google.com", "142.250.79.46");
    cache_inserir(&cache, "github.com", "140.82.121.4");
    cache_inserir(&cache, "python.org", "151.101.36.223");
    cache_inserir(&cache, "wikipedia.org", "208.80.154.224");
    cache_inserir(&cache, "amazon.com", "54.239.28.85");
    cache_inserir(&cache, "netflix.com", "54.74.73.31");
    cache_inserir(&cache, "youtube.com", "142.250.80.46");

    printf("Entradas: %d\n\n", cache.tamanho);

    const char *consultas[] = {"google.com", "github.com", "example.com",
                                "python.org", "invalid.xyz", "netflix.com"};
    int nc = 6;

    printf("Consultas:\n");
    for (int i = 0; i < nc; i++) {
        const char *ip = cache_buscar(&cache, consultas[i]);
        if (ip) printf("  %s -> %s (hit)\n", consultas[i], ip);
        else    printf("  %s -> NAO ENCONTRADO (miss)\n", consultas[i]);
    }

    printf("\nHits: %d | Misses: %d\n", cache.hits, cache.misses);

    cache_liberar(&cache);
    return 0;
}
