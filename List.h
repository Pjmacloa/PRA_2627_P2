#ifndef LIST_H          // Guarda de inclusión: si LIST_H no está definido...
#define LIST_H          // ...lo definimos, así el fichero se procesa solo una vez

// Interfaz genérica (clase abstracta pura) de una lista de elementos de tipo T.
template <typename T>   // "template" = la clase es genérica: T se decide al usarla
class List {
public:
    virtual ~List() = default;                 // Destructor virtual: borra bien objetos derivados vía puntero a List

    virtual void insert(int pos, T e) = 0;     // "= 0" => virtual PURO: las clases hijas DEBEN implementarlo
    virtual void append(T e) = 0;              // Inserta al final
    virtual void prepend(T e) = 0;             // Inserta al principio
    virtual T remove(int pos) = 0;             // Elimina y devuelve el elemento de la posición pos
    virtual T get(int pos) const = 0;          // Devuelve el elemento de pos (const: no modifica la lista)
    virtual int search(T e) const = 0;         // Posición de la 1ª aparición de e, o -1
    virtual bool empty() const = 0;            // ¿Lista vacía?
    virtual int size() const = 0;              // Nº de elementos
};

#endif                  // Fin de la guarda de inclusión
