#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
#include "mylib.h"
#include <windows.h>
using std::string;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    string failas = getFile();
    std::ifstream fin(failas);

    std::map<string, std::set<int>> kryzmineNuoroda;
    std::map<string, int> skaicius;

    string eilute;
    int eilNr = 0;
    while (std::getline(fin, eilute)) {
        eilNr++;
        std::istringstream srautas(eilute);
        string zodis;
        while (srautas >> zodis) {
            clean(zodis);
            if (!zodis.empty()) {
                skaicius[zodis]++;
                kryzmineNuoroda[zodis].insert(eilNr);
            }
        }
    }
    fin.close();

    // žodžiai pasikartojantys >1 kartą
    {
        std::ofstream fout("zodziai.txt");
        for (auto& p : skaicius)
            if (p.second > 1)
                fout << p.first << ": " << p.second << '\n';
    }

    // cross-reference lentelė
    {
        std::ofstream fout("kryzmineNuoroda.txt");
        for (auto& p : kryzmineNuoroda) {
            if (skaicius[p.first] > 1) {
                fout << p.first << ": ";
                bool pirmas = true;
                for (int nr : p.second) {
                    if (!pirmas) fout << ", ";
                    fout << nr;
                    pirmas = false;
                }
                fout << '\n';
            }
        }
    }

        // URL ištraukimas
    std::ifstream fin2(failas);
    std::string visastekstas((std::istreambuf_iterator<char>(fin2)),
                              std::istreambuf_iterator<char>());
    fin2.close();

    std::regex urlRegex("(https?://[^\\s<>\"']+|www\\.[^\\s<>\"']+|[a-zA-Z0-9]([a-zA-Z0-9\\-]*[a-zA-Z0-9])?\\.(?:lt|com|org|net|edu|gov|io|eu|lv|ee|de|uk|fr)(?:/[^\\s<>\"']*)?)"  );

    std::ofstream fout3("url.txt");
    std::set<string> rasti;
    auto pradzia = std::sregex_iterator(visastekstas.begin(), visastekstas.end(), urlRegex);
    auto pabaiga = std::sregex_iterator();
    for (auto it = pradzia; it != pabaiga; ++it) {
        string url = (*it)[0].str();
        while (!url.empty() && (url.back()=='.' || url.back()==','))
            url.pop_back();
        if (rasti.insert(url).second)
            fout3 << url << '\n';
    }

    std::cout << "Sukurta:\n"
              << "  zodziai.txt         - (žodžiai pasikartojantys >1 kartą)\n"
              << "  kryzmineNuoroda.txt - cross-reference (zodis: eilutes)\n"
              << "  url.txt             - rasti URL\n";
    return 0;
}
