#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <CoreWindow.h> 

#include "GamePraktik.h"

#define B "\033[34m"
#define D "\033[35m"
#define Y "\033[36m"
#define W "\033[0m"

using namespace std;
using namespace chrono;

int ques()
{
    system("chcp 1251>null"); // кодировка Windows-1251
    srand(time(NULL));
    cout << "\033[2J\033[1;1H"; // очистка консоли

    cout << "\nВАШ ВИБІР - ВГАДАЙ СЛОВО\n\n";

    ifstream file("riddle.txt");
    if (!file) {
        cout << "Такого файлу немає!" << endl;
        return 1;
    }

    vector<string> arr;
    string line;
    while (getline(file, line)) {
        arr.push_back(line);
    }
    file.close();

    int sizeAr = arr.size();
    //for (int i = 0; i < sizeAr; i++) {
    //    cout << arr[i] << endl;
    //}

    char sim[100];
    int used[100];
    
    cout << endl;
    bool gra = true;
    int choice1 = 0, countWords=0;
    string maybeWords;
    auto startPlayer = high_resolution_clock::now();
    double straf=0;
    double strafWord = 0;
    int randRow = -1;
    while (gra) {
        while (randRow==-1) {
            if (randRow == -1) {
                int countProv = 0;
                for (int i = 0; i < arr.size(); i++) {
                    if (arr[i] == "-") countProv++;
                }
                if (countProv == arr.size()) {
                    auto endPlayer = high_resolution_clock::now();
                    duration<double> elapsedPlayer = endPlayer - startPlayer;
                    double timePlayer = elapsedPlayer.count();
                    cout << "\nВІТАЮ! ВИ ВГАДАЛИ ВСІ СЛОВА ЗА " << timePlayer + straf << " СЕКУНД!\n";
                    gra = false;
                    randRow=-2;
                }

                do {
                    randRow = rand() % arr.size();
                } while (arr[randRow] == "-" && gra==true);
            }
        }
        if (!gra) break;
        string word = arr[randRow].substr(0, arr[randRow].find('|'));
        int razmer = word.size();
        for (int i = 0; i < razmer; i++) {
            sim[i] = word[i];
        }
        int used[100];
        for (int i = 0; i <= 100; i++) {
            used[i] = 0;
        }
        int count = 0;
        cout << D <<"\nЗашифроване слово: ";
        while (count < razmer) {
            int randIndex = rand() % razmer;
            if (used[randIndex] == 0) {
                used[randIndex] = 1;
                cout << sim[randIndex];
                count++;
            }
        }
        cout << W;

        auto startWord = high_resolution_clock::now();
        cout << B << "\n[1] Написати можливе слово\n[2] Дати підсказу\n[0] Закінчити гру\nВаш вибір: "<<W;

        if (!(cin >> choice1)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "УВАГА! Виберіть [1] або [2]!\n";
            continue;
        }
        switch (choice1) {
        case 0: {
            if (countWords > 0) {
                auto endPlayer = high_resolution_clock::now();
                duration<double> elapsedPlayer = endPlayer - startPlayer;
                double timePlayer = elapsedPlayer.count();
                cout << "Ви вгадали " << countWords << " слова за " << timePlayer + straf << " секунд.";
                gra = false;
                break;
            }
            else {
                cout << "Ви нічого не вгадали.";
                gra = false;
                break;
            }
        }
        case 1: {
            cout <<Y<< "Введіть слово, яке гадаєте вірним: "<<W;
            cin >> maybeWords;
            auto endWord = high_resolution_clock::now();
            duration<double> elapsedWord = endWord - startWord;
            double timeWord = elapsedWord.count();
            if (maybeWords == word) {
                cout << "Ви вгадали слово, за " << timeWord+strafWord<<" секунд.";
                countWords++;
                arr[randRow] = "-";
                strafWord = 0;
                randRow = -1;
            }
            break;
        }
        case 2: {
            if(arr[randRow] != "-") {
                cout << Y<<"\nПідсказка: ";
                cout << arr[randRow].substr(arr[randRow].find('|') + 1);
                straf += 10;
                strafWord += 10;
                cout << " | за це +10 секунд к часу!"<<W<<endl;
                break;
            }
        default:
            cout << "УВАГА! Виберіть [1] або [2]!\n";
            break;
        }
        }
    }


    cout << "\n[1] Menu\n[2] Exit\n-> ";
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
