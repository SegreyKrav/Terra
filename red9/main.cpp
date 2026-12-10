#include <iostream>
#include <clocale>

using namespace std;

// 1. Вывод цифр числа слева направо
void printDigits(long long n) {
    if (n < 10) {
        cout << n;
        return;
    }
    printDigits(n / 10);
    cout << " " << (n % 10);
}

// 2. Рекурсивная проверка, есть ли выбранная цифра в списке цифр числа N
bool hasDigit(long long n, int target) {
    if (n == 0) return false;
    if (n % 10 == target) return true;
    return hasDigit(n / 10, target);
}

// 3. Рекурсивная печать пробелов для выравнивания
void printSpaces(int count) {
    if (count <= 0) return;
    cout << " ";
    printSpaces(count - 1);
}

// 4. Рекурсивная печать строки из повторяющихся цифр
void printRow(int count, int digit) {
    if (count <= 0) return;
    cout << digit;
    if (count > 1) cout << " ";
    printRow(count - 1, digit);
}

// 5. Рекурсивное построение самой пирамиды
void printPyramid(int current, int height, int digit) {
    if (current > height) return;

    printSpaces(height - current); // отступ слева для центрирования
    printRow(current, digit);      // цифры текущего этажа
    cout << "\n";

    printPyramid(current + 1, height, digit); // переход на следующий этаж
}

int main() {
    setlocale(LC_ALL, "Russian");

    long long n;
    cout << "Введите натуральное число N: ";
    cin >> n;

    if (n <= 0) {
        cout << "Ошибка: должно быть N > 0\n";
        return 1;
    }

    cout << "Цифры числа: ";
    printDigits(n);
    cout << "\n\n";

    int vertex, height;
    cout << "Выберите цифру из списка для вершины пирамиды: ";
    cin >> vertex;

    if (vertex < 0 || vertex > 9 || !hasDigit(n, vertex)) {
        cout << "Ошибка: этой цифры нет в списке!\n";
        return 1;
    }

    cout << "Введите высоту пирамиды: ";
    cin >> height;

    if (height <= 0) {
        cout << "Ошибка: высота должна быть больше 0\n";
        return 1;
    }

    cout << "\nПирамида:\n";
    printPyramid(1, height, vertex);

    return 0;
}
