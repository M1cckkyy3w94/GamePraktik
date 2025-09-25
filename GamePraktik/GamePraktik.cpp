#include <iostream>
#include "ques.h"
#include "book.h"
#include "spiv.h"

#define G "\033[32m"
#define W "\033[0m"

using namespace std;

int main()
{
    system("chcp 1251>null");
    cout << G <<"\tКолекція ігор\n";
    cout << "[1] Швидкість друку\n[2] Вгадай слово \n[3] Розгадай загадку\n\n"<<W<<"Ваш вибір : ";
    short choice;
    cin >> choice;
    int res = 0;

    switch (choice) {
    case 1: res = book(); break;
    case 2: res = ques(); break;
    case 3: res = spiv(); break;
    default: cout << "Немає такого проекту\n";  break;
    }


    return 0;
}
