#include <iostream>
#include <vector>
#include <chrono>
#include <CoreWindow.h> 

#include "GamePraktik.h"

using namespace std;
using namespace chrono;

vector <string> words{ "speed", "animal", "apple", "banana", "menu" };

string rndWords() {
    return words[rand()%words.size()];
}

void modeW() {
    cout << "Вам надається випадкове слово, введіть його швидше.\nДля старту гри - ENTER";
    cin.ignore();
    string res = rndWords();
    cout << endl << "\033[33m" << res << "\033[0m" << endl;
    auto startPlayer = high_resolution_clock::now();
    string user;
    while (res != user) {
        cin >> user;
        if (res == user)break;
        cout << "Введено слово не вірне! Спробуйте ще раз.\n";
    }
    auto endPlayer = high_resolution_clock::now();
    duration<double> elapsedPlayer = endPlayer - startPlayer;
    double timePlayer = elapsedPlayer.count();
    cout << "Ваш час: " << timePlayer << endl;

    cout << "\nДрукує комп'ютер ";
    auto startComp = high_resolution_clock::now();
    for (int i = 0; i < 3; i++) {
        cout << ".";
        Sleep(1000);
    }
    auto stopComp = high_resolution_clock::now();
    duration<double> elapsedComp = stopComp - startComp;
    int ramdom = 500 + rand() % 1500;
    double timeComp = elapsedComp.count();
    cout << "\nЧас комп'ютера: " << timeComp << endl;

    if (timeComp > timePlayer) {
        cout << "Комп'тер переміг!"<<endl;
    }
    else if (timeComp < timePlayer) {
        cout << "Переміг плеєр!"<<endl;
    }
    cout << endl;
}

void modTwo() {
    cout << "Введіть максимальну кількість слів за 1 хвилину. Для початку натисніть - ENTER" << endl;
    cin.ignore();

    string user_word;
    int count = 0;

    auto start = high_resolution_clock::now();
    while (true) {
        string res = rndWords();
        cout << endl << "\033[33m" << res << "\033[0m" << endl;
        cin >> user_word;

        if (res == user_word) {
            count++;
        }
        else {
            cout << "Введено слово не вірне! Спробуйте ще раз.\n";
        }

        auto endPlayer = high_resolution_clock::now();
        duration<double> elapsedPlayer = endPlayer - start;
        double end = elapsedPlayer.count();
        if (end >= 10) {
            break;
        }
        
    }
    cout << "Ви ввели правильно: " << count << endl;
}

int book()
{
    system("chcp 1251>null");
    srand(time(NULL));
    cout << "\033[2J\033[1;1H";
    cout << "\nВАШ ВИБІР - ШВИДКІСТЬ РУХУ\n\n";

    cout << "Меню гри:\n[1] Режим по слову\n[2] - Друк за 1 хв\nШо обираєте? ";
    int game;
    cin >> game;
    switch (game) {
    case 1:
        modeW();
        break;
    case 2:
        modTwo();
        break;
    default: cout << "Відсутній режим!";
        break;
    }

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



    return 0;
}
