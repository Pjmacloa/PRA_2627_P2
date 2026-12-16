#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <ostream>
#include <string>

// Par clave -> valor. Todas las comparaciones se hacen SOLO por la clave.
template <typename V>
class TableEntry {
public:
    std::string key;                             // Clave
    V value;                                     // Valor

    TableEntry(std::string key, V value) : key(key), value(value) {}   // Con clave y valor
    TableEntry(std::string key) : key(key), value() {}                 // Solo clave (value() = valor por defecto de V)
    TableEntry() : key(""), value() {}                                 // Clave vacía

    friend bool operator==(const TableEntry<V>& a, const TableEntry<V>& b) { return a.key == b.key; }
    friend bool operator!=(const TableEntry<V>& a, const TableEntry<V>& b) { return a.key != b.key; }
    friend bool operator<(const TableEntry<V>& a, const TableEntry<V>& b) { return a.key < b.key; }   // Orden lexicográfico
    friend bool operator>(const TableEntry<V>& a, const TableEntry<V>& b) { return a.key > b.key; }

    friend std::ostream& operator<<(std::ostream& out, const TableEntry<V>& te) {
        out << "('" << te.key << "' => " << te.value << ")";
        return out;
    }
};

#endif
