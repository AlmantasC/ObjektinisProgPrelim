#include <iostream>
#include <map>
#include "mylib.h"
#include <windows.h>
#include <fstream>

using std::string;

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    std::map<string, int> A;
    string x, failas=getFile();

    std::ifstream fin(failas);
    while (fin>>x) {
        clean(x);
        if (!x.empty()) ++A[x];
    }

    std::ofstream fout("zodziai.txt");
    for (auto i: A) if (i.second>1) fout<< i.first<<": "<< i.second<< '\n';
    return 0;
}
