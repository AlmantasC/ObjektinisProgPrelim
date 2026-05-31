#include "mylib.h"
#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>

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

void clean(std::string &s){
    for (int i = 0; i < s.size(); i++) {
        s[i]=tolower(s[i]);
        if (s[i]==',' || s[i]=='-' || s[i]=='?' || s[i]=='.' || s[i]=='"' || s[i]=='!' || s[i]==':' || s[i]==';' || s[i]=='(' || s[i]==')' || s[i]=='<' || s[i]=='>' || s[i]=='\'' || s[i]=='„'|| s[i]=='“' || s[i]=='–') {
            s.erase(i, 1);
            i--;
        }
    }
}
