#include <iostream>
#include "HashTable.h"

int main() {
    HashTable<int> ht(7);
    ht.insert("One", 1); ht.insert("Two", 2); ht.insert("Three", 3);
    ht.insert("Four", 4); ht.insert("Five", 5); ht.insert("Six", 6); ht.insert("Ten", 10);
    std::cout << ht << std::endl;
    std::cout << "entries = " << ht.entries() << ", capacity = " << ht.capacity() << std::endl;
    std::cout << "ht[\"Four\"] = " << ht["Four"] << std::endl;
    std::cout << "remove(Two) = " << ht.remove("Two") << ", entries = " << ht.entries() << std::endl;
    try { ht.insert("One", 11); } catch (std::runtime_error& e) { std::cout << "Excepcion: " << e.what() << std::endl; }
    try { ht.search("Nope"); }    catch (std::runtime_error& e) { std::cout << "Excepcion: " << e.what() << std::endl; }
    return 0;
}
