// Разработка онлайн-системы кафе 
// Чеснокова, Стулова, Ермолаева, Пальвинская, Макутин - группа 2ИСиП-625

// за структуру, сборку в единый проект и остальные функции отвечала Чеснокова Вероника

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

struct Dish { int id; string category, name; double price; };
struct CartItem { Dish dish; int quantity; };
struct Reservation { int table; string time; };

HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

void color(int c) { SetConsoleTextAttribute(consoleHandle, c); }
void clearScreen() { system("cls"); }
void pauseScreen() { cout << "\nНажмите любую клавишу..."; _getch(); }

int readNumber(const string& prompt, int minV, int maxV) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minV && x <= maxV) {
            cin.ignore(10000, '\n');
            return x;
        }
        cout << "Введите число от " << minV << " до " << maxV << ".\n";
        cin.clear(); cin.ignore(10000, '\n');
    }
}

int chooseOption(const vector<string>& opts, bool allowBack = true) {
    int selected = 0;
    while (true) {
        clearScreen();
        cout << "- - - - - - - - - - - - - - - - - - - - -\n";
        cout << "                К А Ф Е \n";
        cout << "- - - - - - - - - - - - - - - - - - - - -\n\n";
        for (int i = 0; i < (int)opts.size(); ++i) {
            if (i == selected) { color(14); cout << "  >> " << opts[i] << " <<\n"; color(7); }
            else cout << "     " << opts[i] << "\n";
        }

        cout << "\nСтрелки вверх/вниз - перемещение, Enter - выбор";
        if (allowBack) cout << ", Пробел - назад";
        cout << "\n";

        int k = _getch();
        if (k == 224 || k == 0) {
            k = _getch();
            if (k == 72 && selected > 0) --selected;
            if (k == 80 && selected < (int)opts.size() - 1) ++selected;
        }
        else if (k == 13) {
            return selected;
        }
        else if (k == 32 && allowBack) { 
            return -1;
        }
    }
}
// Часть 1. Ермолаева Дарья - загрзука меню и столиков, работа с файлами.

vector<Dish> loadMenu() {
    vector<Dish> v;
    ifstream f("C:/Users/252752/Downloads/Cafe_Project/menu.txt");
    if (!f.is_open()) {
        cout << "Не удалось открыть menu.txt. Проверьте папку проекта.\n";
        return v;
    }
    string line;
    while (getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        string a, b, c, d;
        if (!getline(ss, a, ';') || !getline(ss, b, ';') ||
            !getline(ss, c, ';') || !getline(ss, d)) continue;
        try { v.push_back({ stoi(a), b, c, stod(d) }); }
        catch (...) { cout << "Ошибка строки меню: " << line << "\n"; }
    }
    return v;
}

vector<Reservation> loadReservations() {
    vector<Reservation> v;
    ifstream f("C:/Users/252752/Downloads/Cafe_Project/reservations.txt");
    string line;
    while (getline(f, line)) {
        stringstream ss(line);
        string a, b;
        if (!getline(ss, a, ';') || !getline(ss, b)) continue;
        try { v.push_back({ stoi(a), b }); } catch (...) {}
    }
    return v;
}

bool tableFree(int table, const string& time) {
    for (const auto& r : loadReservations())
        if (r.table == table && r.time == time) return false;
    return true;
}

void showTables(const string& time) {
    cout << "\nСтолики на " << time << ":\n";
    for (int i = 1; i <= 8; ++i) {
        cout << "Столик " << i << " - ";
        if (tableFree(i, time)) { color(10); cout << "СВОБОДЕН"; }
        else { color(12); cout << "ЗАНЯТ"; }
        color(7); cout << "\n";
    }
}

void printMenu(const vector<Dish>& dishes) {
    cout << "\n================ МЕНЮ ================\n";
    string category;
    for (const auto& d : dishes) {
        if (category != d.category) {
            category = d.category; color(11);
            cout << "\n--- " << category << " ---\n"; color(7);
        }
        cout << setw(2) << d.id << ". " << left << setw(27) << d.name
             << right << fixed << setprecision(2) << d.price << " руб.\n";
    }
    cout << "======================================\n";
}
// Часть 2. Стулова Ирина внутренние функции с меню и корзиной
void addDish(vector<CartItem>& cart, const vector<Dish>& dishes) {
    printMenu(dishes);
    int id = readNumber("\nНомер блюда (0 - назад): ", 0, 1000);
    if (!id) return;
    for (const auto& d : dishes) if (d.id == id) {
        int q = readNumber("Количество: ", 1, 50);
        bool found = false;
        for (auto& item : cart) if (item.dish.id == id) {
            item.quantity += q; found = true; break;
        }
        if (!found) cart.push_back({ d, q });
        cout << "Товар добавлен в корзину.\n"; return;
    }
    cout << "Блюдо не найдено.\n";
}

double showCart(const vector<CartItem>& cart) {
    double total = 0;
    cout << "\n================ КОРЗИНА ================\n";
    if (cart.empty()) cout << "Корзина пуста.\n";
    for (const auto& x : cart) {
        double sum = x.dish.price * x.quantity;
        cout << x.dish.name << " x" << x.quantity << " = "
             << fixed << setprecision(2) << sum << " руб.\n";
        total += sum;
    }
    cout << "ИТОГО: " << fixed << setprecision(2) << total << " руб.\n";
    cout << "=========================================\n";
    return total;
}

void removeDish(vector<CartItem>& cart) {
    if (cart.empty()) { cout << "Корзина пуста.\n"; return; }
    showCart(cart);
    int id = readNumber("Номер блюда для удаления (0 - назад): ", 0, 1000);
    for (auto it = cart.begin(); it != cart.end(); ++it)
        if (it->dish.id == id && id != 0) {
            cart.erase(it); cout << "Товар удалён.\n"; return;
        }
    if (id) cout << "Такого товара нет.\n";
}

void changeQuantity(vector<CartItem>& cart) {
    if (cart.empty()) { cout << "Корзина пуста.\n"; return; }
    showCart(cart);
    int id = readNumber("Номер блюда (0 - назад): ", 0, 1000);
    if (!id) return;
    for (auto it = cart.begin(); it != cart.end(); ++it)
        if (it->dish.id == id) {
            int q = readNumber("Новое количество (0 - удалить): ", 0, 50);
            if (!q) cart.erase(it); else it->quantity = q;
            cout << "Корзина обновлена.\n"; return;
        }
    cout << "Такого товара нет.\n";
}


// Часть 3. Макутин Данир - работа с чеком
void saveReceipt(const vector<CartItem>& cart, double total,
                 const string& type, const string& details, const string& time) {
    ofstream f("receipt.txt");
    f << "========================================\n";
    f << "                 КАФЕ - ЧЕК\n";
    f << "========================================\n";
    f << "Тип заказа: " << type << "\n";
    f << "Детали: " << details << "\nВремя: " << time << "\n\n";
    for (const auto& x : cart)
        f << x.dish.name << " x" << x.quantity << " = "
          << fixed << setprecision(2) << x.dish.price * x.quantity << " руб.\n";
    f << "\nИТОГО: " << fixed << setprecision(2) << total << " руб.\n";
    f << "Оплата: успешно (демонстрационный режим)\nСпасибо за заказ!\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    vector<Dish> dishes = loadMenu();
    if (dishes.empty()) {
        cout << "Меню пустое или menu.txt не найден.\n";
        pauseScreen(); return 0;
    }
    // Часть 4.  Пальвинская Виктория - внешнее меню, выбор формата (доставка/ самовывоз/ на месте)
    string type, details, time;
    int start = chooseOption({
        "Оформить заказ в кафе / забронировать столик",
        "Заказать доставку", "Выход"
    });
    if (start == 2) return 0;

    if (start == 1) {
        type = "Доставка";
        clearScreen();
        cout << "ОФОРМЛЕНИЕ ДОСТАВКИ\nАдрес доставки: ";
        getline(cin, details);
        while (details.empty()) { cout << "Введите адрес: "; getline(cin, details); }
        cout << "Желаемое время (например, 18:30): ";
        getline(cin, time);
    } else {
        int place = chooseOption({ "За столиком", "Самовывоз" });
        if (place == 0) {
            type = "Посещение кафе";
            clearScreen();
            cout << "Время бронирования (например, 18:30): ";
            getline(cin, time);
            showTables(time);
            int table = readNumber("\nВыберите столик (1-8): ", 1, 8);
            while (!tableFree(table, time)) {
                cout << "Этот столик занят. Выберите другой.\n";
                showTables(time);
                table = readNumber("Номер столика (1-8): ", 1, 8);
            }
            ofstream f("reservations.txt", ios::app);
            f << table << ";" << time << "\n";
            details = "Столик №" + to_string(table);
        } else {
            type = "Самовывоз"; details = "Самовывоз из кафе";
            cout << "Время самовывоза (например, 18:30): ";
            getline(cin, time);
        }
    }


    vector<CartItem> cart;
    bool running = true;
    while (running) {
        int c = chooseOption({
            "Показать меню и добавить блюдо",
            "Перейти в корзину",
            "Завершить выбор и оформить заказ"
        });
        if (c == 0) {
            clearScreen(); addDish(cart, dishes); pauseScreen();
        } else if (c == 1) {
            bool inCart = true;
            while (inCart) {
                int k = chooseOption({
                    "Показать корзину", "Добавить блюдо",
                    "Удалить блюдо", "Изменить количество", "Назад"
                });
                if (k == 0) { clearScreen(); showCart(cart); pauseScreen(); }
                else if (k == 1) { clearScreen(); addDish(cart, dishes); pauseScreen(); }
                else if (k == 2) { clearScreen(); removeDish(cart); pauseScreen(); }
                else if (k == 3) { clearScreen(); changeQuantity(cart); pauseScreen(); }
                else inCart = false;
            }
        } else running = false;
    }

    if (cart.empty()) {
        cout << "\nКорзина пуста. Заказ отменён.\n"; pauseScreen(); return 0;
    }

    clearScreen();
    double total = showCart(cart);
    int confirm = chooseOption({ "Подтвердить заказ и оплатить", "Отмена" });
    if (confirm == 1) { cout << "Заказ не оплачен.\n"; pauseScreen(); return 0; }

    cout << "\nПроводится демонстрационная оплата...\n";
    saveReceipt(cart, total, type, details, time);
    color(10); cout << "\nОплата прошла успешно! Заказ оформлен.\n"; color(7);
    cout << "Чек сохранён в receipt.txt.\nСпасибо, что выбрали наше кафе!\n";
    pauseScreen();
    return 0;
}
