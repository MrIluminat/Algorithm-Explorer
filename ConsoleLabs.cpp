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
    case 3: exeName = "ASD LAB 3.exe"; labTitle = "Динамическое программирование"; break;
    case 4: exeName = "ASD LAB 4.exe"; labTitle = "Алгоритмы на графах"; break;
    case 5: exeName = "ASD LAB 5.exe"; labTitle = "Обходы графов"; break;
    case 6: exeName = "ASD LAB 6.exe"; labTitle = "Списки"; break;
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