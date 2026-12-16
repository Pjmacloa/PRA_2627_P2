#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"          // Cubetas: listas enlazadas de la Práctica 1

// Diccionario con tabla hash y encadenamiento (cada cubeta es una lista).
template <typename V>
class HashTable : public Dict<V> {
private:
    int n;                                       // Nº de pares almacenados
    int max;                                     // Nº de cubetas
    ListLinked<TableEntry<V>>* table;            // Array de cubetas

    // Función hash: suma de los códigos ASCII mod max.
    int h(std::string key) {
        int sum = 0;
        for (char c : key) sum += static_cast<unsigned char>(c);
        return sum % max;
    }

public:
    HashTable(int size) : n(0), max(size), table(new ListLinked<TableEntry<V>>[size]) {}   // Crea 'size' listas vacías
    ~HashTable() { delete[] table; }                                                       // delete[] llama al destructor de cada lista

    int capacity() { return max; }

    void insert(std::string key, V value) override {
        int b = h(key);                                          // Cubeta que le corresponde
        if (table[b].search(TableEntry<V>(key)) != -1)           // == compara solo la clave
            throw std::runtime_error("Key '" + key + "' already exists!");
        table[b].prepend(TableEntry<V>(key, value));             // Insertar al principio es O(1)
        n++;
    }

    V search(std::string key) override {
        int b = h(key);
        int pos = table[b].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Key '" + key + "' not found!");
        return table[b].get(pos).value;
    }

    V remove(std::string key) override {
        int b = h(key);
        int pos = table[b].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Key '" + key + "' not found!");
        TableEntry<V> e = table[b].remove(pos);
        n--;
        return e.value;
    }

    int entries() override { return n; }

    V operator[](std::string key) { return search(key); }        // tabla["clave"]

    friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
        out << "==============\n\n";
        for (int i = 0; i < th.max; i++)
            out << "== Cubeta " << i << " ==\n\n" << th.table[i] << "\n\n";
        out << "==============\n";
        return out;
    }
};

#endif
