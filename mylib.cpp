#include "mylib.h"
#include <iostream>
#include <fstream>
#include <map>
#include <stdexcept>
#include <unicode/unistr.h>
#include <unicode/uchar.h>

std::string getFile() {
    std::string failas;
    std::cout << "Iveskite failo pavadinima: ";
    std::cin >> failas;
    while (true) {
        try {
            std::ifstream fin(failas);
            if (!fin.is_open())
                throw std::runtime_error("Failas \"" + failas + "\" nerastas");
            fin.close();
            return failas;
        } catch (const std::runtime_error &e) {
            std::cout << e.what() << ", pabandykite dar karta: ";
            std::cin >> failas;
        }
    }
}

// ICU-based Unicode-aware lowercase + punctuation strip
void clean(std::string &s) {
    // Convert UTF-8 -> ICU UnicodeString, lowercase, back to UTF-8
    icu::UnicodeString us = icu::UnicodeString::fromUTF8(s);
    us.toLower();
    s.clear();
    us.toUTF8String(s);

    // Strip punctuation using ICU's u_charType
    std::string result;
    result.reserve(s.size());
    const char *p = s.c_str();
    const char *end = p + s.size();
    while (p < end) {
        // Decode one UTF-8 codepoint
        UChar32 cp;
        int32_t i = 0;
        U8_NEXT(p, i, (int32_t)(end - p), cp);
        if (cp < 0) { p++; continue; } // invalid byte, skip

        int8_t cat = u_charType(cp);
        // Keep letters (Lu/Ll/Lt/Lm/Lo) and decimal digits
        bool keep = (cat == U_UPPERCASE_LETTER || cat == U_LOWERCASE_LETTER ||
                     cat == U_TITLECASE_LETTER || cat == U_MODIFIER_LETTER  ||
                     cat == U_OTHER_LETTER      || cat == U_DECIMAL_DIGIT_NUMBER);
        if (keep) {
            for (int32_t j = 0; j < i; j++)
                result += p[j];
        }
        p += i;
    }
    s = std::move(result);
}

std::unordered_set<std::string> loadTlds(const std::string &path) {
    std::unordered_set<std::string> tlds;
    std::ifstream f(path);
    if (!f.is_open()) return tlds;
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line[0] != '#')
            tlds.insert(line);
    }
    return tlds;
}

void findBySubstring(const std::set<std::string> &zodziai, const std::string &paieska, std::ostream &out) {
    int kiekis = 0;
    for (auto it = zodziai.rbegin(); it != zodziai.rend(); ++it) {
        if (it->find(paieska) != std::string::npos) {
            out << *it << '\n';
            kiekis++;
        }
    }
    if (kiekis == 0)
        out << "(nerasta)\n";
}
