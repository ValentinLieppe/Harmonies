#include <iostream>
#include "jeu.h"

using namespace harmonie;

int main() {
    Jeu::getInstance();
    std::cout << "Bienvenue dans le jeu Harmonies !" << std::endl;
    return 0;
}
