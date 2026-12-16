#include <iostream>
#include "BSNode.h"

int main() {
    BSNode<int> izq(3), der(18), raiz(15, &izq, &der);
    std::cout << raiz << " (izq=" << *raiz.left << ", der=" << *raiz.right << ")" << std::endl;
    return 0;
}
