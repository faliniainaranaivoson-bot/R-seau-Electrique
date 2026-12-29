#include "commun/hpp/DynamicArray.hpp"
#include <cassert>
#include <iostream>
#include <memory>

int main(){
    pg::DynamicArray<int> a;
    for (int i = 0; i < 10; ++i) a.push_back(i);
    assert(a.taille() == 10 && a[9] == 9);

    pg::DynamicArray<int> copie = a;
    copie[0] = 42;
    assert(a[0] == 0); 

    a.erase(a.begin() + 1);
    assert(a.taille() == 9 && a[1] == 2);

    bool leve = false;
    try { a[9]; } catch (const std::out_of_range &) { leve = true; }
    assert(leve);

    pg::DynamicArray<std::unique_ptr<int>> p;
    for (int i = 0; i < 6; ++i) p.push_back(std::make_unique<int>(i));
    p.erase(p.begin());
    assert(p.taille() == 5 && *p[0] == 1);

    std::cout << "DynamicArray : OK\n";
}