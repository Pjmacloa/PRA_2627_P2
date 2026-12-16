#ifndef NODE_H
#define NODE_H

#include <ostream>

// Nodo genérico de una secuencia enlazada.
template <typename T>
class Node {
public:
    T data;                                      // Dato guardado
    Node<T>* next;                               // Puntero al siguiente nodo (nullptr si es el último)

    Node(T data, Node<T>* next = nullptr)        // next vale nullptr si no se indica
        : data(data), next(next) {}              // Lista de inicialización de atributos

    friend std::ostream& operator<<(std::ostream& out, const Node<T>& node) {
        out << node.data;                        // Solo imprime el dato
        return out;
    }
};

#endif
