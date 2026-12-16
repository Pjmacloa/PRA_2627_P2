#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "List.h"
#include "Node.h"

// Lista implementada con nodos enlazados (memoria dispersa).
template <typename T>
class ListLinked : public List<T> {
private:
    Node<T>* first;                              // Primer nodo (nullptr si vacía)
    int n;                                       // Nº de elementos

    void check(int pos, int top) const {
        if (pos < 0 || pos > top)
            throw std::out_of_range("Posicion invalida: " + std::to_string(pos));
    }

public:
    ListLinked() : first(nullptr), n(0) {}       // Lista vacía

    ~ListLinked() override {                     // Libera todos los nodos
        while (first != nullptr) {
            Node<T>* aux = first->next;          // 1) Guarda el siguiente
            delete first;                        // 2) Libera el actual
            first = aux;                         // 3) Avanza
        }                                        // 4) Repite hasta el final
    }

    void insert(int pos, T e) override {
        check(pos, n);
        if (pos == 0) {
            first = new Node<T>(e, first);       // Nuevo nodo al principio que apunta al antiguo primero
        } else {
            Node<T>* prev = first;
            for (int i = 0; i < pos - 1; i++)    // Se coloca en el nodo anterior a pos
                prev = prev->next;
            prev->next = new Node<T>(e, prev->next);   // Enlaza el nuevo nodo en medio
        }
        n++;
    }
    void append(T e) override { insert(n, e); }
    void prepend(T e) override { insert(0, e); }

    T remove(int pos) override {
        check(pos, n - 1);
        Node<T>* del;                            // Nodo que se va a eliminar
        if (pos == 0) {
            del = first;
            first = first->next;                 // El segundo pasa a ser primero
        } else {
            Node<T>* prev = first;
            for (int i = 0; i < pos - 1; i++)
                prev = prev->next;
            del = prev->next;
            prev->next = del->next;              // Salta el nodo eliminado
        }
        T e = del->data;                         // Guarda el dato antes de liberar
        delete del;
        n--;
        return e;
    }

    T get(int pos) const override {
        check(pos, n - 1);
        Node<T>* aux = first;
        for (int i = 0; i < pos; i++)            // Recorrido O(n): no hay acceso directo
            aux = aux->next;
        return aux->data;
    }

    int search(T e) const override {
        Node<T>* aux = first;
        int i = 0;
        while (aux != nullptr) {
            if (aux->data == e) return i;
            aux = aux->next;
            i++;
        }
        return -1;
    }

    bool empty() const override { return n == 0; }
    int size() const override { return n; }

    T operator[](int pos) const { return get(pos); }

    friend std::ostream& operator<<(std::ostream& out, const ListLinked<T>& list) {
        out << "List => [";
        Node<T>* aux = list.first;
        while (aux != nullptr) {
            out << aux->data;
            if (aux->next != nullptr) out << ", ";
            aux = aux->next;
        }
        out << "]";
        return out;
    }
};

#endif
