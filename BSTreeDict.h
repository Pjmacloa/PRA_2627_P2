#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "BSTree.h"

// Diccionario implementado con un ABB de TableEntry<V> (ordenado por clave).
// Actúa de "proxy": delega todo en BSTree.
template <typename V>
class BSTreeDict : public Dict<V> {
private:
    BSTree<TableEntry<V>>* tree;

public:
    BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}
    ~BSTreeDict() { delete tree; }

    void insert(std::string key, V value) override { tree->insert(TableEntry<V>(key, value)); }
    V search(std::string key) override { return tree->search(TableEntry<V>(key)).value; }

    V remove(std::string key) override {
        V v = search(key);                               // Si no existe, lanza excepción aquí
        tree->remove(TableEntry<V>(key));
        return v;
    }

    int entries() override { return tree->size(); }
    V operator[](std::string key) { return search(key); }

    friend std::ostream& operator<<(std::ostream& out, const BSTreeDict<V>& bs) {
        out << *bs.tree;                                 // Reutiliza el << del BSTree
        return out;
    }
};

#endif
