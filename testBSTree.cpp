#include <iostream>
#include "BSTree.h"

int main() {
    BSTree<int> t;
    int v[] = {15, 7, 18, 3, 11, 21, 9};
    for (int x : v) t.insert(x);
    std::cout << "inorden: " << t << "(size = " << t.size() << ")" << std::endl;
    std::cout << "search(11) = " << t.search(11) << ", t[21] = " << t[21] << std::endl;
    t.remove(9);  std::cout << "sin 9 (hoja):        " << t << std::endl;
    t.remove(18); std::cout << "sin 18 (1 hijo):     " << t << std::endl;
    t.remove(15); std::cout << "sin 15 (2 hijos):    " << t << std::endl;
    try { t.insert(7); }  catch (std::runtime_error& e) { std::cout << "Excepcion: " << e.what() << std::endl; }
    try { t.search(99); } catch (std::runtime_error& e) { std::cout << "Excepcion: " << e.what() << std::endl; }
    return 0;
}
