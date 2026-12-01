#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <windows.h>

using namespace std;

// 1. Структура предметной области (поля разных типов: string, int, double, bool)
struct Character {
    string fio;          // ФИО персонажа (string)
    string category;     // Категория: "Мультфильм", "Игра", "Фильм" (string)
    int birthYear;       // Год рождения (int)
    double bmi;          // Индекс массы тела (double)
    bool isFemale;       // Пол: true - женский, false - мужской (bool)
};

// Структура узла односвязного списка
struct Node {
    Character data;
    Node* next;
};

// 2. Добавление элемента в начало списка
void pushFront(Node*& head, const Character& ch) {
    Node* newNode = new Node{ ch, head };
    head = newNode;
}

// Ввод нового персонажа с клавиатуры и добавление в список
void addCharacterFromInput(Node*& head) {
    Character newCh;
    int catChoice, genderChoice;

    cout << "\n=== Добавление нового персонажа ===" << endl;
    cout << "Введите ФИО персонажа: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очистка буфера перед getline
    getline(cin, newCh.fio);

    cout << "Выберите категорию (1 - Мультфильм, 2 - Игра, 3 - Фильм): ";
    cin >> catChoice;
    if (catChoice == 1) newCh.category = "Мультфильм";
    else if (catChoice == 2) newCh.category = "Игра";
    else newCh.category = "Фильм";

    cout << "Введите год рождения: ";
    cin >> newCh.birthYear;

    cout << "Введите ИМТ (например, 21.5): ";
    cin >> newCh.bmi;

    cout << "Выберите пол (1 - Мужской, 2 - Женский): ";
    cin >> genderChoice;
    newCh.isFemale = (genderChoice == 2);

    pushFront(head, newCh);
    cout << "Персонаж \"" << newCh.fio << "\" успешно добавлен в начало списка!\n" << endl;
}

// Вывод всего списка на экран в виде ровной таблицы
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Список пуст." << endl;
        return;
    }

    const Node* current = head;
    int index = 1;

    cout << "\n========================= Список персонажей =========================" << endl;
    cout << left << setw(4) << "№"
         << setw(31) << "ФИО"
         << setw(13) << "Категория"
         << setw(11) << "Год рожд."
         << setw(8) << "ИМТ"
         << "Пол" << endl;
    cout << string(77, '-') << endl;

    while (current != nullptr) {
        cout << left << setw(4) << index
             << setw(31) << current->data.fio
             << setw(13) << current->data.category
             << setw(11) << current->data.birthYear
             << setw(8) << fixed << setprecision(2) << current->data.bmi
             << (current->data.isFemale ? "Женский" : "Мужской") << endl;

        current = current->next;
        index++;
    }
    cout << "=====================================================================\n" << endl;
}

// Индивидуальное задание: фильтрация списка с выровненным табличным выводом
void printFiltered(const Node* head, bool useYear, int maxYear,
                   bool useGender, bool targetFemale,
                   bool useCategory, const string& targetCategory) {
    cout << "\n========================= Результаты поиска =========================" << endl;
    const Node* current = head;
    int foundCount = 0;

    while (current != nullptr) {
        bool yearOk = !useYear || (current->data.birthYear < maxYear);
        bool genderOk = !useGender || (current->data.isFemale == targetFemale);
        bool catOk = !useCategory || (current->data.category == targetCategory);

        if (yearOk && genderOk && catOk) {
            if (foundCount == 0) {
                cout << left << setw(4) << "№"
                     << setw(31) << "ФИО"
                     << setw(13) << "Категория"
                     << setw(11) << "Год рожд."
                     << setw(8) << "ИМТ"
                     << "Пол" << endl;
                cout << string(77, '-') << endl;
            }
            foundCount++;
            cout << left << setw(4) << foundCount
                 << setw(31) << current->data.fio
                 << setw(13) << current->data.category
                 << setw(11) << current->data.birthYear
                 << setw(8) << fixed << setprecision(2) << current->data.bmi
                 << (current->data.isFemale ? "Женский" : "Мужской") << endl;
        }
        current = current->next;
    }

    if (foundCount == 0) {
        cout << "Персонажей, подходящих под выбранные условия, не найдено." << endl;
    } else {
        cout << string(77, '-') << endl;
        cout << "Найдено записей: " << foundCount << endl;
    }
    cout << "=====================================================================\n" << endl;
}

// Полное освобождение динамической памяти
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Node* head = nullptr;

    // 3. Заполнение списка начальными 25 персонажами
    // Фильмы
    pushFront(head, { "Старк Энтони Эдвардович",      "Фильм",      1970, 23.96, false });
    pushFront(head, { "Романова Наталья Альяновна",   "Фильм",      1984, 20.42, true  });
    pushFront(head, { "Уик Джонатан Йорданович",      "Фильм",      1964, 24.28, false });
    pushFront(head, { "Грейнджер Гермиона Джиновна",  "Фильм",      1979, 20.20, true  });
    pushFront(head, { "Паркер Питер Бенджаминович",   "Фильм",      2001, 23.67, false });

    // Игры
    pushFront(head, { "Крофт Лара Ричардовна",        "Игра",       1992, 19.38, true  });
    pushFront(head, { "Кеннеди Леон Скоттович",       "Игра",       1977, 24.07, false });
    pushFront(head, { "Шепард Джон Александрович",    "Игра",       2054, 25.38, false });

    // Мультфильмы («Холодное сердце», «Аркейн», «Лунтик», «Барбоскины»)
    pushFront(head, { "Эльзова Анна Агнарровна",      "Мультфильм", 2001, 19.10, true  });
    pushFront(head, { "Вандер Виолетта Паудеровна",   "Мультфильм", 2000, 21.38, true  });
    pushFront(head, { "Лунтиков Лунтик Лунович",      "Мультфильм", 2006, 18.18, false });
    pushFront(head, { "Кузнечиков Кузя Попрыгунович", "Мультфильм", 2006, 16.33, false });
    pushFront(head, { "Божья Мила Коровкина",         "Мультфильм", 2007, 16.34, true  });
    pushFront(head, { "Пчелёнок Пчел Трудолюбивич",   "Мультфильм", 2006, 16.29, false });
    pushFront(head, { "Гусениц Вупсень Пупсеневич",   "Мультфильм", 2005, 24.31, false });
    pushFront(head, { "Гусениц Пупсень Вупсеневич",   "Мультфильм", 2005, 25.00, false });
    pushFront(head, { "Шершуля Шер Генералович",      "Мультфильм", 1965, 27.59, false });
    pushFront(head, { "Капа Баба Пчеловна",           "Мультфильм", 1968, 31.63, true  });
    pushFront(head, { "Корнеев Корней Корнеевич",     "Мультфильм", 1975, 26.34, false });
    pushFront(head, { "Барбоскина Роза Геннадьевна",  "Мультфильм", 2011, 18.03, true  });
    pushFront(head, { "Барбоскин Дружок Геннадьевич", "Мультфильм", 2012, 19.04, false });
    pushFront(head, { "Барбоскин Гена Геннадьевич",   "Мультфильм", 2014, 18.07, false });
    pushFront(head, { "Барбоскина Лиза Геннадьевна",  "Мультфильм", 2015, 17.33, true  });
    pushFront(head, { "Барбоскин Малыш Геннадьевич",  "Мультфильм", 2018, 15.88, false });
    pushFront(head, { "Барбоскина Мама Антоновна",    "Мультфильм", 1985, 20.20, true  });

    int choice;
    do {
        cout << "================ МЕНЮ ================" << endl;
        cout << "1. Вывести весь список персонажей" << endl;
        cout << "2. Фильтр: рожденные до определенного года" << endl;
        cout << "3. Фильтр: по полу (Мужской / Женский)" << endl;
        cout << "4. Фильтр: по категории (Мультфильм / Игра / Фильм)" << endl;
        cout << "5. Комбинированный фильтр (год + пол + категория)" << endl;
        cout << "6. Добавить нового персонажа" << endl;
        cout << "0. Выход и очистка памяти" << endl;
        cout << "Выберите пункт меню: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                printList(head);
                break;
            }
            case 2: {
                int maxYear;
                cout << "Введите год (показать рожденных ДО этого года): ";
                cin >> maxYear;
                printFiltered(head, true, maxYear, false, false, false, "");
                break;
            }
            case 3: {
                int g;
                cout << "Выберите пол (1 - Мужской, 2 - Женский): ";
                cin >> g;
                printFiltered(head, false, 0, true, (g == 2), false, "");
                break;
            }
            case 4: {
                int c;
                cout << "Выберите категорию (1 - Мультфильм, 2 - Игра, 3 - Фильм): ";
                cin >> c;
                string cat = (c == 1) ? "Мультфильм" : (c == 2) ? "Игра" : "Фильм";
                printFiltered(head, false, 0, false, false, true, cat);
                break;
            }
            case 5: {
                int maxYear, g, c;
                cout << "Введите год (рожденные ДО этого года): ";
                cin >> maxYear;
                cout << "Выберите пол (1 - Мужской, 2 - Женский): ";
                cin >> g;
                cout << "Выберите категорию (1 - Мультфильм, 2 - Игра, 3 - Фильм): ";
                cin >> c;
                string cat = (c == 1) ? "Мультфильм" : (c == 2) ? "Игра" : "Фильм";
                printFiltered(head, true, maxYear, true, (g == 2), true, cat);
                break;
            }
            case 6: {
                addCharacterFromInput(head);
                break;
            }
            case 0: {
                cout << "Очистка памяти и завершение работы..." << endl;
                break;
            }
            default: {
                cout << "Ошибка: неверный пункт меню!\n" << endl;
                break;
            }
        }
        } while (choice != 0);
// Обязательная очистка динамической памяти
deleteList(head);
return 0;
}
