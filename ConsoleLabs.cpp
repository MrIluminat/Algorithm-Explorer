#include "ConsoleLabs.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

void RunConsoleLab(int labIndex) {
    const char* exeName = nullptr;
    const char* labTitle = nullptr;
    switch (labIndex) {
    case 3: exeName = "lab3.exe"; labTitle = "Динамическое программирование"; break;
    case 4: exeName = "lab4.exe"; labTitle = "Алгоритмы на графах"; break;
    case 5: exeName = "lab5.exe"; labTitle = "Обходы графов"; break;
    case 6: exeName = "lab6.exe"; labTitle = "Списки"; break;
    default: return;
    }
    cout << "\n[Algorithm Explorer]: Визуальная реализация лабы " << labIndex << " не готова, запуск программы в терминале.\n";
    cout << "\n[Algorithm Explorer]: Запущена лаба " << labIndex << " (" << labTitle << ").\n";
    ifstream f(exeName, ios::binary);
    f.close();
    string cmd = "start \"\" \"";
    cmd += exeName;
    cmd += "\"";
    system(cmd.c_str());
}