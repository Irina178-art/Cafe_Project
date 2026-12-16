void saveReceipt(const vector<CartItem>& cart, double total,
    const string& type, const string& details, const string& time) {
    ofstream f("receipt.txt");
    f << "========================================\n";
    f << "                 Кафе - Чек\n";
    f << "========================================\n";
    f << "Тип заказа: " << type << "\n";
    f << "Детали: " << details << "\nВремя: " << time << "\n\n";
    for (const auto& x : cart)
        f << x.dish.name << " x" << x.quantity << " = "
        << fixed << setprecision(2) << x.dish.price * x.quantity << " руб.\n";
    f << "\nИтого: " << fixed << setprecision(2) << total << " руб.\n";
    f << "Оплата: успешно (демонстрационный режим)\nСпасибо за заказ!\n";
}