#include <iostream>
#include <map>
#include <set>
#include <unordered_set>
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
#include "mylib.h"

using std::string;

// Build a regex alternation from the TLD set, longest first (already sorted in tlds.txt)
std::string buildTldAlt(const std::unordered_set<string> &tlds) {
    // Sort longest first so greedy match prefers e.g. "travelersinsurance" over "travel"
    std::vector<string> v(tlds.begin(), tlds.end());
    std::sort(v.begin(), v.end(), [](const string &a, const string &b){
        return a.size() > b.size();
    });
    std::string alt;
    for (const auto &t : v) {
        if (!alt.empty()) alt += '|';
        alt += t;
    }
    return alt;
}

int main() {
    // Load TLD list
    auto tlds = loadTlds("tlds.txt");
    if (tlds.empty()) {
        std::cerr << "Ispejimas: tlds.txt nerastas arba tuscias, naudojamas atsarginis TLD sarasas.\n";
        for (const auto &t : {"lt","com","org","net","edu","gov","io","eu","lv","ee","de","uk","fr"})
            tlds.insert(t);
    }

    // --- 1 & 2: Žodžių skaičiavimas + cross-reference ---
    string failas = getFile();
    std::ifstream fin(failas);

    std::map<string, std::set<int>> kryzmineNuoroda;
    std::map<string, int> skaicius;
    std::set<string> visiZodziai;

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
                visiZodziai.insert(zodis);
            }
        }
    }
    fin.close();

    // 1: zodziai.txt
    {
        std::ofstream fout("zodziai.txt");
        for (auto &p : skaicius)
            if (p.second > 1)
                fout << p.first << ": " << p.second << '\n';
    }

    // 2: kryzmineNuoroda.txt
    {
        std::ofstream fout("kryzmineNuoroda.txt");
        for (auto &p : kryzmineNuoroda) {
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

    // --- 3: URL ištraukimas su IANA TLD ---
    std::ifstream fin2(failas);
    string visastekstas((std::istreambuf_iterator<char>(fin2)),
                         std::istreambuf_iterator<char>());
    fin2.close();

    string tldAlt = buildTldAlt(tlds);
    // Pattern: https?://...  |  www....  |  host.TLD(/path)?
    string pattern =
        "(https?://[^\\s<>\"']+"
        "|www\\.[^\\s<>\"']+"
        "|(?:[a-zA-Z0-9](?:[a-zA-Z0-9\\-]*[a-zA-Z0-9])?[.])*[a-zA-Z0-9](?:[a-zA-Z0-9\\-]*[a-zA-Z0-9])?[.](?:" + tldAlt + ")(?![a-zA-Z])(?:/[^\\s<>\"']*)?)";

    std::regex urlRegex(pattern, std::regex::icase);

    std::ofstream fout3("url.txt");
    std::set<string> rasti;
    auto pr = std::sregex_iterator(visastekstas.begin(), visastekstas.end(), urlRegex);
    for (auto it = pr; it != std::sregex_iterator(); ++it) {
        string url = (*it)[0].str();
        while (!url.empty() && (url.back() == '.' || url.back() == ','))
            url.pop_back();
        if (rasti.insert(url).second)
            fout3 << url << '\n';
    }

    std::cout << "Atlikta!\n"
              << "  zodziai.txt         - dazni zodziai su skaiciumi\n"
              << "  kryzmineNuoroda.txt - cross-reference (zodis: eilutes)\n"
              << "  url.txt             - rasti URL\n\n";

    // --- 4: Paieška pagal subeilutę ---
    std::cout << "Iveskite ieskoma dali: ";
    string paieska;
    std::cin.ignore();
    std::getline(std::cin, paieska);

    if (!paieska.empty()) {
        string paieskaMaz = paieska;
        clean(paieskaMaz);

        std::cout << "Isvesti i (f)aila ar (e)krana? ";
        char pasirinkimas;
        std::cin >> pasirinkimas;

        if (pasirinkimas == 'f' || pasirinkimas == 'F') {
            std::ofstream fout4("paieska.txt");
            fout4 << "Fragmentas: \"" << paieskaMaz << "\"\n";
            findBySubstring(visiZodziai, paieskaMaz, fout4);
            std::cout << "  paieska.txt         - paieskas rezultatai\n";
        } else {
            std::cout << "Fragmentas: \"" << paieskaMaz << "\"\n";
            findBySubstring(visiZodziai, paieskaMaz, std::cout);
        }
    }

    return 0;
}
