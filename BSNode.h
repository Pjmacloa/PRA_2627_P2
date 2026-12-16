#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

// Nodo de un árbol binario de búsqueda.
template <typename T>
class BSNode {
public:
    T elem;                                      // Elemento
    BSNode<T>* left;                             // Hijo izquierdo (menores)
    BSNode<T>* right;                            // Hijo derecho (mayores)

    BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr)
        : elem(elem), left(left), right(right) {}

    friend std::ostream& operator<<(std::ostream& out, const BSNode<T>& bsn) {
        out << bsn.elem;
        return out;
    }
};

#endif
