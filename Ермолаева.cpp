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
        try { v.push_back({ stoi(a), b }); }
        catch (...) {}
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
        if (tableFree(i, time)) { color(10); cout << "свободен"; }
        else { color(12); cout << "занят"; }
        color(7); cout << "\n";
    }
}

void printMenu(const vector<Dish>& dishes) {
    cout << "\n================ Меню ================\n";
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
