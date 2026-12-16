#include <iostream>
#include "TableEntry.h"

int main() {
    TableEntry<int> a("uno", 1), b("uno", 99), c("dos", 2);
    std::cout << a << " " << c << std::endl;
    std::cout << "a==b (misma clave): " << (a == b) << ", a!=c: " << (a != c) << std::endl;
    std::cout << "c<a: " << (c < a) << ", a>c: " << (a > c) << std::endl;
    return 0;
}
