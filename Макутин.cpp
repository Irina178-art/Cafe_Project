int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    vector<Dish> dishes = loadMenu();
    if (dishes.empty()) {
        cout << "Меню пустое или menu.txt не найден.\n";
        pauseScreen(); return 0;
    }

    string type, details, time;
    int start = chooseOption({
        "Оформить заказ в кафе / забронировать столик",
        "Заказать доставку", "Выход"
        });
    if (start == 2) return 0;

    if (start == 1) {
        type = "доставка";
        clearScreen();
        cout << "Оформление доставки\nАдрес доставки: ";
        getline(cin, details);
        while (details.empty()) { cout << "Введите адрес: "; getline(cin, details); }
        cout << "Желаемое время (например, 18:30): ";
        getline(cin, time);
    }
    else {
        int place = chooseOption({ "За столиком", "Самовывоз" });
        if (place == 0) {
            type = "посещение кафе";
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
        }
        else {
            type = "самовывоз"; details = "Самовывоз из кафе";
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
        }
        else if (c == 1) {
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
        }
        else running = false;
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