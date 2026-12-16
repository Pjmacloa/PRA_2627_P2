#ifndef DICT_H
#define DICT_H

#include <string>

// Interfaz del TAD Diccionario: pares clave (string) -> valor (V).
template <typename V>
class Dict {
public:
    virtual ~Dict() = default;
    virtual void insert(std::string key, V value) = 0;   // runtime_error si la clave ya existe
    virtual V search(std::string key) = 0;               // runtime_error si no existe
    virtual V remove(std::string key) = 0;               // elimina y devuelve el valor; runtime_error si no existe
    virtual int entries() = 0;                           // nº de pares
};

#endif
