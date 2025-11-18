#include <iostream>
#include <Windows.h>
using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "uk_UA");

    const int MAX_PRODUCTS = 100;
    const int NAME_LEN = 30;

    char names[MAX_PRODUCTS][NAME_LEN];
    double prices[MAX_PRODUCTS];
    int quantities[MAX_PRODUCTS];
    int productCount = 5;

    system("cls");
    
#pragma region BootSystem

    // Розробив симуляцію запуску системи
    
    cout << "=== Ultra Bulka 3000 ===\n";
    cout << "System is booting...";
    Sleep(5000);
    system("cls");
    Sleep(500);
    cout << "Maded by Arduino";
    Sleep(1000);
    system("cls");
#pragma endregion

    double adminBalance = 0;
    bool running = true;

    while (running) {
        system("cls");
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Адміністратор\n";
        cout << "2. Покупець\n";
        cout << "3. Вихід\n";
        cout << "Ваш вибір: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            system("cls");
            char password[10];
            cout << "Введіть пароль адміністратора: ";
            cin >> password;

            if (password[0] == '1' && password[1] == '2' && password[2] == '3' && password[3] == '4' && password[4] == '\0') {
                int adminChoice = -1;
                while (adminChoice != 4) {
                    system("cls");
                    cout << "\n--- Режим адміністратора ---\n";
                    cout << "1. Змінити ціну булочки\n";
                    cout << "2. Додати новий вид булочки\n";
                    cout << "3. Переглянути баланс\n";
                    cout << "4. Вийти в головне меню\n";
                    cout << "Ваш вибір: ";
                    cin >> adminChoice;

                    if (adminChoice == 1) {
                        system("cls");
                        cout << "Введіть номер булочки: ";
                        int num;
                        cin >> num;
                        if (num > 0 && num <= productCount) {
                            cout << "Нова ціна: ";
                            cin >> prices[num - 1];
                            cout << "Ціну змінено.\n";
                        }
                        else cout << "Невірний номер булочки.\n";
                        system("pause");
                    }
                    else if (adminChoice == 2) {
                        system("cls");
                        if (productCount < MAX_PRODUCTS) {
                            cout << "Назва нової булочки: ";
                            cin >> names[productCount];
                            cout << "Ціна: ";
                            cin >> prices[productCount];
                            cout << "Кількість: ";
                            cin >> quantities[productCount];
                            productCount++;
                            cout << "Булочку додано.\n";
                        }
                        else cout << "Досягнуто максимуму булочок.\n";
                        system("pause");
                    }
                    else if (adminChoice == 3) {
                        system("cls");
                        cout << "Баланс автомата: " << adminBalance << " грн\n";
                        system("pause");
                    }
                    else if (adminChoice == 4) {
                        system("cls");
                        cout << "Початкова кількість булочок: " << productCount << endl;
                        for (int i = 0; i < productCount; i++) {
                            cout << "Булочка " << i + 1 << ":\n";
                            cout << "Назва: ";
                            cin >> names[i];
                            cout << "Ціна (грн): ";
                            cin >> prices[i];
                            cout << "Кількість: ";
                            cin >> quantities[i];
                        }

                    }
                }
            }
            else {
                cout << "Невірний пароль.\n";
                system("pause");
            }
        }
        else if (choice == 2) {
            system("cls");
            cout << "\n--- Меню булочок ---\n";
            for (int i = 0; i < productCount; i++) {
                cout << i + 1 << ". " << names[i] << " — " << prices[i]
                    << " грн (залишок: " << quantities[i] << ")\n";
            }

            cout << "Оберіть булочку: ";
            int num;
            cin >> num;

            if (num > 0 && num <= productCount && quantities[num - 1] > 0) {
                cout << "Скільки булочок бажаєте купити? ";
                int count;
                cin >> count;

                if (count > 0 && count <= quantities[num - 1]) {
                    double total = prices[num - 1] * count;
                    cout << "До сплати: " << total << " грн\n";
                    cout << "Спосіб оплати (1 - готівка, 2 - картка): ";
                    int payMethod;
                    cin >> payMethod;

                    if (payMethod == 1) {
                        double cash;
                        cout << "Внесіть суму: ";
                        cin >> cash;
                        if (cash >= total) {
                            cout << "Ваша здача: " << cash - total << " грн\n";
                            adminBalance += total;
                            quantities[num - 1] -= count;
                            cout << "Дякуємо за покупку.\n";
                        }
                        else cout << "Недостатньо коштів.\n";
                    }
                    else if (payMethod == 2) {
                        cout << "Оплата карткою успішна.\n";
                        adminBalance += total;
                        quantities[num - 1] -= count;
                    }
                }
                else cout << "Недостатня кількість булочок.\n";
            }
            else cout << "Невірний вибір.\n";
            system("pause");
        }
        else if (choice == 3) {
            running = false;
            system("cls");
            cout << "До побачення.\n";
        }
        else {
            cout << "Невірна опція. Програму перезапустіть.\n";
            system("pause");
        }
    }

    return 0;
}
