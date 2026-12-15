#include <iostream>
#include <vector>
#include <windows.h>
#include <string>
using namespace std;

void drawTree(int h) {

    for (int i = 1; i <= h; ++i) {
        cout << string(h - i, ' ')
             << string(2 * i - 1, '*')
             << '\n';
    }


    for (int i = 0; i < 2; ++i) {
        cout << string(h - 1, ' ') << "||" << '\n';
    }
}



int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    vector<int> temp{-10, -12, -4, 5, 11, 20, 19, 16, 11, 0, -6, -13};

    cout << "Исходные температуры: ";
    for (auto it = temp.cbegin(); it != temp.cend(); ++it) {
        cout << *it << " ";
    }
    cout << "\n";

    int belowZero = 0;
    for (auto it = temp.cbegin(); it != temp.cend(); ++it) {
        if (*it < 0) {
            ++belowZero;
        }
    }

    for (auto it = temp.begin(); it != temp.end(); ++it) {
        if (*it > 30) {
            *it = 30;
        }
    }

    cout << "Количество месяцов с температурой ниже нуля: " << belowZero << "\n";

    cout << "Температуры после замены выше +30 на +30: ";
    for (auto it = temp.cbegin(); it != temp.cend(); ++it) {
        cout << *it << " ";
    }
    cout << "\n";

    cout << "В обратном порядке: ";
    for (auto it = temp.crbegin(); it != temp.crend(); ++it) {
        cout << *it << " ";
    }
    cout << "\n";

    cout << "Введите команду: ";
    string cmd;
    cin >> cmd;

    if (cmd == "tree" || cmd == "?") {
        drawTree(7);   // высота ёлочки
    }


    return 0;
}
