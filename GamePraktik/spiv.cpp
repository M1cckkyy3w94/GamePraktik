#include <iostream>
#include <string>
#include <fstream>
#include <chrono>

#include "GamePraktik.h"


using namespace std;
using namespace chrono;

int spiv()
{
    system("chcp 1251>null");
    srand(time(NULL));

    ofstream file("info.txt", ios::app);
    if (!file) {
        cout << "Такого файлу немає!"<<endl;
        return 0;
    }

    int count = 0;
    const int riddle = 8, col=2;
    string arr[riddle][col]
    {
        {"Йде то в гору, то з гори, але залишається на місці", "дорога"},
        {"По якій тварині ходять люди і проїжджають машини", "зебра"},
        {"Зав'язати можна, а розв'язати не можна", "розмова"},
        {"Перед яким простим смертним навіть президент знімає шапку", "перукар"},
        {"Без рук, без ніг, а малювати вміє", "тінь"},
        {"Біжить, а ніг не має", "річка"},
        {"Крила є — не літає, очі є — не моргає", "окуляри"},
        {"Не людина, а говорить", "дзвінок"}
    };
    int randNum = rand() % riddle;
    cout << "Загадка: " << arr[randNum][0]<<endl;
   /* cout << "Слово: " << arr[randNum][1] << endl;*/
    string answer = arr[randNum][1];
    int answerSize = answer.length();
    string answerShift = "";


    for (int i = 0; i < answerSize; i++) {
        answerShift += "*";
    }
    cout << answerShift << endl;

    auto startPlayer = high_resolution_clock::now();
    while (true) {
        cout << "\nМеню: \n[1] Літера\n[2] Слово\n[3] Підсказка\n[4] Вихід\nВаш вибір: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            char letter;
            cout << "Введіть літеру: ";
            cin >> letter;
            int a = 0;
            for (int i = 0; i < answerSize; i++) {
                if (letter == answer[i] && answerShift[i] == '*') {
                    answerShift[i] = letter;
                    a = 1;
                }
            }
            if (a == 0) {
                cout << "Такої літери немає." << endl;
            }
            else {
                cout << "Слово: " << answerShift << endl;
            }
        }
        else if (choice == 2) {
            string word;
            cout << "Введіть слово: ";
            cin >> word;
            if (word == answer) {
                cout << "Ви вгадали!" << endl;
                count++;
                break;
            }
            else {
                cout << "Відповідь не вірна. Спробуй ще раз." << endl;
                continue;
            }
        }
        else if (choice == 3) {
            int randdd = rand() % answerSize;
            char rand1 = answer[randdd];
            for (int i = 0; i < answerSize; i++) {
                if (rand1==answer[i]&&answerShift[i] == '*') {                    
                    answerShift[i] = rand1;
                }
            }
            cout << "Підсказка: "<< answerShift <<endl;
        }
        else if (choice == 4) {
            cout << "Гра завершилась";

        }
    }

    auto endPlayer = high_resolution_clock::now();
    duration<double> elapsedPlayer = endPlayer - startPlayer;
    double timePlayer = elapsedPlayer.count();
    file << count << ") Слово '" << answer << "' було вгадано за " << timePlayer << "сек." << endl;
    cout << "Статистику збережено!";


    cout << endl;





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
