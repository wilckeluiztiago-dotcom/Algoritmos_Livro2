"""
BST — Catálogo de Biblioteca Digital
Autor: Luiz Tiago Wilcke

Cenário: Sistema de biblioteca que usa uma Árvore Binária de Busca
para gerenciar um catálogo de livros com inserção, busca e remoção.
"""


class No:
    def __init__(self, isbn, titulo, autor):
        self.isbn = isbn
        self.titulo = titulo
        self.autor = autor
        self.esq = None
        self.dir = None


class BST:
    def __init__(self):
        self.raiz = None
        self.tamanho = 0

    def inserir(self, isbn, titulo, autor):
        self.raiz = self._inserir(self.raiz, isbn, titulo, autor)
        self.tamanho += 1

    def _inserir(self, no, isbn, titulo, autor):
        if no is None:
            return No(isbn, titulo, autor)
        if isbn < no.isbn:
            no.esq = self._inserir(no.esq, isbn, titulo, autor)
        elif isbn > no.isbn:
            no.dir = self._inserir(no.dir, isbn, titulo, autor)
        else:
            no.titulo = titulo
            no.autor = autor
            self.tamanho -= 1  # Atualização, não inserção nova
        return no

    def buscar(self, isbn):
        return self._buscar(self.raiz, isbn)

    def _buscar(self, no, isbn):
        if no is None:
            return None
        if isbn == no.isbn:
            return no
        elif isbn < no.isbn:
            return self._buscar(no.esq, isbn)
        else:
            return self._buscar(no.dir, isbn)

    def remover(self, isbn):
        self.raiz = self._remover(self.raiz, isbn)

    def _remover(self, no, isbn):
        if no is None:
            return None
        if isbn < no.isbn:
            no.esq = self._remover(no.esq, isbn)
        elif isbn > no.isbn:
            no.dir = self._remover(no.dir, isbn)
        else:
            self.tamanho -= 1
            if no.esq is None:
                return no.dir
            if no.dir is None:
                return no.esq
            # Encontrar sucessor in-order (menor da subárvore dir)
            suc = self._minimo(no.dir)
            no.isbn = suc.isbn
            no.titulo = suc.titulo
            no.autor = suc.autor
            self.tamanho += 1  # Compensar decremento na recursão
            no.dir = self._remover(no.dir, suc.isbn)
        return no

    def _minimo(self, no):
        while no.esq is not None:
            no = no.esq
        return no

    def em_ordem(self):
        resultado = []
        self._em_ordem(self.raiz, resultado)
        return resultado

    def _em_ordem(self, no, resultado):
        if no is not None:
            self._em_ordem(no.esq, resultado)
            resultado.append((no.isbn, no.titulo, no.autor))
            self._em_ordem(no.dir, resultado)

    def altura(self):
        return self._altura(self.raiz)

    def _altura(self, no):
        if no is None:
            return -1
        return 1 + max(self._altura(no.esq), self._altura(no.dir))


def main():
    catalogo = BST()

    livros = [
        ("978-85-7522-855-0", "Algoritmos", "Thomas Cormen"),
        ("978-85-7522-438-5", "Estruturas de Dados", "Michael Goodrich"),
        ("978-85-352-7801-4", "Redes de Computadores", "Andrew Tanenbaum"),
        ("978-85-7608-624-6", "Cálculo Vol 1", "James Stewart"),
        ("978-85-216-2627-8", "Física Vol 1", "David Halliday"),
        ("978-85-352-8555-5", "Álgebra Linear", "Gilbert Strang"),
        ("978-85-7780-270-1", "Inteligência Artificial", "Stuart Russell"),
        ("978-85-8055-442-0", "Banco de Dados", "Abraham Silberschatz"),
        ("978-85-7522-073-8", "Compiladores", "Alfred Aho"),
        ("978-85-352-6340-9", "Sistemas Operacionais", "William Stallings"),
    ]

    print("=" * 70)
    print("  CATÁLOGO DE BIBLIOTECA DIGITAL — Árvore Binária de Busca")
    print("=" * 70)

    print("\n📚 Inserindo livros no catálogo...")
    for isbn, titulo, autor in livros:
        catalogo.inserir(isbn, titulo, autor)
        print(f"  ✅ {titulo} ({isbn})")

    print(f"\n📊 Total de livros: {catalogo.tamanho}")
    print(f"📊 Altura da árvore: {catalogo.altura()}")

    print("\n🔍 Busca por ISBN '978-85-7522-855-0':")
    resultado = catalogo.buscar("978-85-7522-855-0")
    if resultado:
        print(f"  Encontrado: {resultado.titulo} — {resultado.autor}")
    else:
        print("  Não encontrado.")

    print("\n🔍 Busca por ISBN '000-00-0000-000-0' (inexistente):")
    resultado = catalogo.buscar("000-00-0000-000-0")
    if resultado:
        print(f"  Encontrado: {resultado.titulo}")
    else:
        print("  ❌ Não encontrado.")

    print("\n📖 Catálogo em ordem (in-order traversal):")
    for isbn, titulo, autor in catalogo.em_ordem():
        print(f"  {isbn} | {titulo:<30} | {autor}")

    isbn_remover = "978-85-352-7801-4"
    print(f"\n🗑️  Removendo livro ISBN {isbn_remover}...")
    catalogo.remover(isbn_remover)
    print(f"  Total após remoção: {catalogo.tamanho}")


if __name__ == "__main__":
    main()
