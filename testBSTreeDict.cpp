#include <iostream>
#include "BSTreeDict.h"

int main() {
    BSTreeDict<int> d;
    d.insert("Two", 2); d.insert("One", 1); d.insert("Three", 3); d.insert("Four", 4);
    std::cout << d << "\nentries = " << d.entries() << std::endl;   // Salida ordenada por clave
    std::cout << "d[\"Three\"] = " << d["Three"] << std::endl;
    std::cout << "remove(One) = " << d.remove("One") << std::endl;
    std::cout << d << std::endl;
    try { d.insert("Two", 22); } catch (std::runtime_error& e) { std::cout << "Excepcion: " << e.what() << std::endl; }
    try { d.remove("Zzz"); }     catch (std::runtime_error& e) { std::cout << "Excepcion: " << e.what() << std::endl; }
    return 0;
}
