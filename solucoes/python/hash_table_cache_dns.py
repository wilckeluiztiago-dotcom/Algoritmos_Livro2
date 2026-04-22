"""
Tabela Hash — Cache DNS
Autor: Luiz Tiago Wilcke

Cenário: Implementação de um cache DNS usando tabela hash com
encadeamento para resolução rápida de nomes de domínio em IPs.
"""


class EntradaDNS:
    def __init__(self, dominio, ip, ttl):
        self.dominio = dominio
        self.ip = ip
        self.ttl = ttl
        self.prox = None


class CacheDNS:
    def __init__(self, capacidade=16):
        self.capacidade = capacidade
        self.tabela = [None] * capacidade
        self.tamanho = 0
        self.colisoes = 0
        self.hits = 0
        self.misses = 0

    def _hash(self, chave):
        """Função de hash DJB2 (Daniel Bernstein)."""
        h = 5381
        for c in chave:
            h = ((h << 5) + h) + ord(c)
        return h % self.capacidade

    def inserir(self, dominio, ip, ttl=300):
        idx = self._hash(dominio)
        atual = self.tabela[idx]
        while atual:
            if atual.dominio == dominio:
                atual.ip = ip
                atual.ttl = ttl
                return
            atual = atual.prox

        nova = EntradaDNS(dominio, ip, ttl)
        if self.tabela[idx] is not None:
            self.colisoes += 1
        nova.prox = self.tabela[idx]
        self.tabela[idx] = nova
        self.tamanho += 1

        if self.tamanho > self.capacidade * 0.75:
            self._rehash()

    def buscar(self, dominio):
        idx = self._hash(dominio)
        atual = self.tabela[idx]
        while atual:
            if atual.dominio == dominio:
                self.hits += 1
                return atual.ip
            atual = atual.prox
        self.misses += 1
        return None

    def remover(self, dominio):
        idx = self._hash(dominio)
        atual = self.tabela[idx]
        ant = None
        while atual:
            if atual.dominio == dominio:
                if ant:
                    ant.prox = atual.prox
                else:
                    self.tabela[idx] = atual.prox
                self.tamanho -= 1
                return True
            ant = atual
            atual = atual.prox
        return False

    def _rehash(self):
        antiga = self.tabela
        self.capacidade *= 2
        self.tabela = [None] * self.capacidade
        self.tamanho = 0
        self.colisoes = 0
        for entrada in antiga:
            atual = entrada
            while atual:
                self.inserir(atual.dominio, atual.ip, atual.ttl)
                atual = atual.prox

    def fator_carga(self):
        return self.tamanho / self.capacidade

    def estatisticas(self):
        buckets_usados = sum(1 for b in self.tabela if b is not None)
        max_cadeia = 0
        for b in self.tabela:
            comprimento = 0
            atual = b
            while atual:
                comprimento += 1
                atual = atual.prox
            max_cadeia = max(max_cadeia, comprimento)
        return buckets_usados, max_cadeia


def main():
    cache = CacheDNS(capacidade=8)

    registros = [
        ("google.com", "142.250.79.46", 300),
        ("github.com", "140.82.121.4", 60),
        ("stackoverflow.com", "151.101.1.69", 120),
        ("python.org", "151.101.36.223", 300),
        ("wikipedia.org", "208.80.154.224", 600),
        ("amazon.com", "54.239.28.85", 60),
        ("microsoft.com", "20.70.246.20", 300),
        ("apple.com", "17.253.144.10", 300),
        ("netflix.com", "54.74.73.31", 60),
        ("linkedin.com", "13.107.42.14", 120),
        ("twitter.com", "104.244.42.193", 60),
        ("facebook.com", "157.240.1.35", 300),
        ("reddit.com", "151.101.1.140", 120),
        ("youtube.com", "142.250.80.46", 300),
    ]

    print("=" * 65)
    print("  CACHE DNS — Tabela Hash com Encadeamento")
    print("=" * 65)

    print("\n📡 Populando cache DNS...")
    for dominio, ip, ttl in registros:
        cache.inserir(dominio, ip, ttl)
        print(f"  + {dominio:<25} → {ip:<20} TTL={ttl}s")

    print(f"\n📊 Estatísticas da tabela:")
    print(f"  Entradas: {cache.tamanho}")
    print(f"  Capacidade: {cache.capacidade}")
    print(f"  Fator de carga: {cache.fator_carga():.2f}")
    print(f"  Colisões: {cache.colisoes}")
    buckets, max_c = cache.estatisticas()
    print(f"  Buckets utilizados: {buckets}/{cache.capacidade}")
    print(f"  Maior cadeia: {max_c}")

    print("\n🔍 Resolvendo domínios (simulação de consultas):")
    consultas = ["google.com", "github.com", "example.com",
                 "python.org", "invalid.xyz", "netflix.com"]
    for dominio in consultas:
        ip = cache.buscar(dominio)
        if ip:
            print(f"  ✅ {dominio:<25} → {ip} (cache hit)")
        else:
            print(f"  ❌ {dominio:<25} → NÃO ENCONTRADO (cache miss)")

    print(f"\n📈 Cache hits: {cache.hits} | Cache misses: {cache.misses}")
    total = cache.hits + cache.misses
    print(f"   Taxa de acerto: {cache.hits/total*100:.1f}%")

    print(f"\n🗑️  Removendo 'twitter.com' do cache...")
    cache.remover("twitter.com")
    print(f"  Entradas restantes: {cache.tamanho}")


if __name__ == "__main__":
    main()
