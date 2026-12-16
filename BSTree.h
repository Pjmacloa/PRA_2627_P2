#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

// ABB genérico. T debe tener ==, < y >.
// Patrón: método público "lanzadera" -> método privado recursivo sobre root.
template <typename T>
class BSTree {
private:
    int nelem;                                   // Nº de elementos
    BSNode<T>* root;                             // Raíz

    // Búsqueda recursiva: devuelve el nodo o lanza excepción si llega a nullptr.
    BSNode<T>* search(BSNode<T>* n, T e) const {
        if (n == nullptr) throw std::runtime_error("Element not found!");
        if (n->elem < e) return search(n->right, e);     // e es mayor: va a la derecha
        if (n->elem > e) return search(n->left, e);      // e es menor: va a la izquierda
        return n;                                        // Ni menor ni mayor: es el buscado
    }

    // Inserción recursiva: devuelve la raíz (posiblemente nueva) del subárbol.
    BSNode<T>* insert(BSNode<T>* n, T e) {
        if (n == nullptr) return new BSNode<T>(e);       // Hueco encontrado: nuevo nodo
        if (n->elem == e) throw std::runtime_error("Element already exists!");
        if (n->elem < e) n->right = insert(n->right, e);
        else n->left = insert(n->left, e);
        return n;
    }

    // Recorrido inorden: izquierda, nodo, derecha => salida ordenada.
    void print_inorder(std::ostream& out, BSNode<T>* n) const {
        if (n != nullptr) {
            print_inorder(out, n->left);
            out << *n << " ";
            print_inorder(out, n->right);
        }
    }

    // Eliminación recursiva.
    BSNode<T>* remove(BSNode<T>* n, T e) {
        if (n == nullptr) throw std::runtime_error("Element not found!");
        if (n->elem < e) {
            n->right = remove(n->right, e);
        } else if (n->elem > e) {
            n->left = remove(n->left, e);
        } else {                                         // Nodo encontrado
            if (n->left != nullptr && n->right != nullptr) {   // Caso 2 hijos:
                n->elem = max(n->left);                        //  copia el máximo del subárbol izquierdo
                n->left = remove_max(n->left);                 //  y elimina ese máximo
            } else {                                           // Caso 0 o 1 hijo:
                BSNode<T>* aux = n;
                n = (n->left != nullptr) ? n->left : n->right; //  lo sustituye su único hijo (o nullptr)
                delete aux;
            }
        }
        return n;
    }

    T max(BSNode<T>* n) const {                          // El máximo es el nodo más a la derecha
        if (n == nullptr) throw std::runtime_error("Empty tree!");
        if (n->right != nullptr) return max(n->right);
        return n->elem;
    }

    BSNode<T>* remove_max(BSNode<T>* n) {                // Elimina el nodo más a la derecha
        if (n->right == nullptr) {
            BSNode<T>* l = n->left;                      // Su hijo izquierdo ocupa su lugar
            delete n;
            return l;
        }
        n->right = remove_max(n->right);
        return n;
    }

    void delete_cascade(BSNode<T>* n) {                  // Postorden: hijos primero, luego el nodo
        if (n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:
    BSTree() : nelem(0), root(nullptr) {}
    ~BSTree() { delete_cascade(root); }

    int size() const { return nelem; }

    T search(T e) const { return search(root, e)->elem; }
    T operator[](T e) const { return search(e); }

    void insert(T e) {
        root = insert(root, e);
        nelem++;                                         // Solo se llega aquí si no hubo excepción
    }

    void remove(T e) {
        root = remove(root, e);
        nelem--;
    }

    friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }
};

#endif
