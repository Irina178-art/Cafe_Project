//  Чеснокова Вероника 

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <clocale>
#include <windows.h>
#include <conio.h>
using namespace std;

HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

void color(int c) { SetConsoleTextAttribute(consoleHandle, c); }
void clearScreen() { system(cls); }
void pauseScreen() { cout  nНажмите любую клавишу...; _getch(); }

int readNumber(const string& prompt, int minV, int maxV) {
    int x;
    while (true) {
        cout  prompt;
        if (cin  x && x = minV && x = maxV) {
            cin.ignore(10000, 'n');
            return x;
        }
        cout  Введите число от   minV   до   maxV  .n;
        cin.clear(); cin.ignore(10000, 'n');
    }
}

int chooseOption(const vectorstring& opts, bool allowBack = true) {
    int selected = 0;
    while (true) {
        clearScreen();
        cout  - - - - - - - - - - - - - - - - - - - - -n;
        cout                  К А Ф Еn;
        cout  - - - - - - - - - - - - - - - - - - - - -nn;
        for (int i = 0; i  (int)opts.size(); ++i) {
            if (i == selected) { color(14); cout       opts[i]   n; color(7); }
            else cout         opts[i]  n;
        }

        cout  nСтрелки вверхвниз - перемещение, Enter - выбор;
        if (allowBack) cout  , Пробел - назад;
        cout  n;

        int k = _getch();
        if (k == 224  k == 0) {
            k = _getch();
            if (k == 72 && selected  0) --selected;
            if (k == 80 && selected  (int)opts.size() - 1) ++selected;
        }
        else if (k == 13) {
            return selected;
        }
        else if (k == 32 && allowBack) {
            return -1;
        }
    }
}