#include <iostream>
#include <map>
#include <string>
#include <iomanip>
#include <Windows.h>
#include <vector>
std::map<std::string, std::map<std::string, double>> items;
std::string names[9];

void fillItems() {

    items["фруктовый сок"]["яблочный"] = 80;
    items["фруктовый сок"]["апельсиновый"] = 112;
    items["фруктовый сок"]["абрикосовый"] = 76;
    items["фруктовый сок"]["грушевый"] = 78;


    items["овощной сок"]["томатный"] = 98;
    items["овощной сок"]["луковый"] = 73;
    items["овощной сок"]["огуречный"] = 68;


    items["чай"]["чесночный"] = 130;
    items["чай"]["петрушевый"] = 123;

    names[0] = "яблочный";
    names[1] = "апельсиновый";
    names[2] = "абрикосовый";
    names[3] = "грушевый";
    names[4] = "томатный";
    names[5] = "луковый";
    names[6] = "огуречный";
    names[7] = "чесночный";
    names[8] = "петрушевый";
}

void showMenu() {
    std::cout << "\n===================================================\n";
    std::cout << "                     МЕНЮ\n";
    std::cout << "===================================================\n";
    std::cout << "1. Яблочный сок (80 руб/л)\n";
    std::cout << "2. Апельсиновый сок (112 руб/л)\n";
    std::cout << "3. Абрикосовый сок (76 руб/л)\n";
    std::cout << "4. Грушевый сок (78 руб/л)\n";
    std::cout << "5. Томатный сок (98 руб/л)\n";
    std::cout << "6. Луковый сок (73 руб/л)\n";
    std::cout << "7. Огуречный сок (68 руб/л)\n";
    std::cout << "8. Чесночный чай (130 руб/л)\n";
    std::cout << "9. Петрушевый чай (123 руб/л)\n";
    std::cout << "0. Завершить покупку\n";
    std::cout << "===================================================\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    std::cout << "\t\t\t\tМагазин: 'Сок и радость света'\n\n";

    fillItems();

    struct Purchase {
        std::string name;
        std::string category;
        double price;
        double amount;
        double total;
    };

    std::vector<Purchase> purchases;
    int choice;
    double amount;
    double totalSum = 0;
    double discountSum = 0;
    const double THRESHOLD_FOR_DISCOUNT = 1000;


    double parsleyTeaAmount = 0;
    double onionJuiceAmount = 0;

    while (true) {
        showMenu();
        std::cout << "Выберите товар (0-9): ";
        std::cin >> choice;

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > 9) {
            std::cout << "Нет такого товара!\n";
            continue;
        }

        std::cout << "Введите количество (литры): ";
        std::cin >> amount;

        if (amount <= 0) {
            std::cout << "Введите корректное количество!\n";
            continue;
        }


        std::string name = names[choice - 1];
        std::string category = "";
        double price = 0;

        if (choice <= 4) category = "фруктовый сок";
        else if (choice <= 7) category = "овощной сок";
        else category = "чай";

        price = items[category][name];
        double itemTotal = price * amount;


        Purchase purchase;
        purchase.name = name;
        purchase.category = category;
        purchase.price = price;
        purchase.amount = amount;
        purchase.total = itemTotal;
        purchases.push_back(purchase);


        if (name == "петрушевый") {
            parsleyTeaAmount += amount;
        }
        if (name == "луковый") {
            onionJuiceAmount += amount;
        }

        totalSum += itemTotal;
        std::cout << "Товар добавлен в чек!\n";
    }


    std::cout << "\n===================================================\n";
    std::cout << "                     ЧЕК\n";
    std::cout << "===================================================\n";
    std::cout << std::left << std::setw(20) << "Товар"
        << std::setw(10) << "Цена/л"
        << std::setw(10) << "Кол-во"
        << std::setw(12) << "Сумма"
        << std::endl;
    std::cout << "---------------------------------------------------\n";

    for (const auto& purchase : purchases) {
        std::string displayName = purchase.name;
        if (purchase.category == "чай") {
            displayName += " чай";
        }
        else {
            displayName += " сок";
        }

        std::cout << std::left << std::setw(20) << displayName
            << std::setw(10) << purchase.price
            << std::setw(10) << purchase.amount
            << std::setw(12) << purchase.total
            << std::endl;
    }

    std::cout << "\n---------------------------------------------------\n";
    std::cout << "Сумма без скидок: " << totalSum << " руб.\n";

    double finalSum = totalSum;


    if (parsleyTeaAmount >= 3.0) {
        double parsleyDiscount = 0;
        for (auto& purchase : purchases) {
            if (purchase.name == "петрушевый") {
                parsleyDiscount += purchase.total * 0.05;
            }
        }
        if (parsleyDiscount > 0) {
            std::cout << "Скидка 5% на петрушевый чай (3+ л): -" << parsleyDiscount << " руб.\n";
            finalSum -= parsleyDiscount;
            discountSum += parsleyDiscount;
        }
    }


    if (totalSum > THRESHOLD_FOR_DISCOUNT) {
        double totalDiscount = totalSum * 0.13;
        std::cout << "Скидка 13% на весь чек (сумма > " << THRESHOLD_FOR_DISCOUNT << " руб.): -" << totalDiscount << " руб.\n";
        finalSum -= totalDiscount;
        discountSum += totalDiscount;
    }


    if (onionJuiceAmount >= 4.0) {
        int freeLiters = static_cast<int>(onionJuiceAmount) / 4;
        double onionPrice = items["овощной сок"]["луковый"];
        double freeAmount = freeLiters * onionPrice;

        std::cout << "Бесплатные литры лукового сока (" << freeLiters << " л): -" << freeAmount << " руб.\n";
        finalSum -= freeAmount;
        discountSum += freeAmount;
    }

    std::cout << "===================================================\n";
    std::cout << "Общая сумма скидок: " << discountSum << " руб.\n";
    std::cout << "Итоговая сумма к оплате: " << finalSum << " руб.\n";
    std::cout << "===================================================\n";

    return 0;
}