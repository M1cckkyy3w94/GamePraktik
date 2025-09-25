#include <iostream>
#include "GamePraktik.h"

using namespace std;

int spiv()
{
    system("chcp 1251>null");

    cout << "\n[1] Меню\n[2] Вихід\nВаш вибір:";
    int choice;
    cin >> choice;
    int res = 0;
    switch (choice) {
    case 1:
        exit;
        break;
    case 2:
        res = main();
        break;
    default:
        cout << "Error";
        break;
    }

    return 0;
   
}
