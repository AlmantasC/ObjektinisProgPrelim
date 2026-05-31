#include "mylib.h"
#include <iostream>
#include <string>
#include <fstream>
std::string getFile() {
    std::string failas;
    std::cout << "Įveskite failo pavadinimą: ";
    std::cin >> failas;
    while (true) {
        try {
            std::ifstream fin(failas);
            if (!fin.is_open())
                throw std::runtime_error("Failas \"" + failas + "\" nerastas");
            fin.close();
            return failas;
        }
        catch (const std::runtime_error& e) {
            std::cout << e.what() << ", pabandykite dar karta: ";
            std::cin >> failas;
        }
    }
};
