#include <iostream>
#include <typeinfo>
#include <Windows.h>
#include "Array.h"
#include "Decimal.h"
#include "BitString.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Array* objects[4];

  
    Decimal* dec1 = new Decimal(2);
    dec1->setElement(0, 5); 
    dec1->setElement(1, 9); 
    objects[0] = dec1;


    Decimal* dec2 = new Decimal(1);
    dec2->setElement(0, 7);
    objects[1] = dec2;

    BitString* bs1 = new BitString(2, 1);
    objects[2] = bs1;

    BitString* bs2 = new BitString(2, 0);
    bs2->setElement(1, 1);
    objects[3] = bs2;

    cout << "Вивід справжніх типів (RTTI)" << endl;
    for (int i = 0; i < 4; ++i) {
        cout << "Об'єкт [" << i << "] має тип: " << typeid(*objects[i]).name()
            << " | Значення: " << objects[i]->toString() << endl;
    }

    cout << " Демонстрація поліморфного додавання" << endl;

    Array* sum_dec = objects[0]->add(objects[1]);
    cout << objects[0]->toString() << " + " << objects[1]->toString()
        << " = " << sum_dec->toString() << " (Довга десяткова арифметика)" << endl;

    Array* sum_bs = objects[2]->add(objects[3]);
    cout << objects[2]->toString() << " + " << objects[3]->toString()
        << " = " << sum_bs->toString() << " (Двійкове додавання)" << endl;

    cout << "--------------------------------------------------" << endl;

    BitString b3(8, 0);
    b3.setElement(2, 1);
    b3.setElement(5, 1);
    b3.setElement(7, 1);
    cout << "b3: " << b3 << endl;

    BitString b4(8, 1);
    b3.setElement(2, 0);
    b4.setElement(5, 0);
    cout << "b4: " << b4 << endl;

    cout << "b3[2] дорівнює: " << (int)b3[2] << endl;

    cout << "b3 & b4 (AND): " << (b3 & b4) << endl;
    cout << "b3 | b4 (OR) : " << (b3 | b4) << endl;
    cout << "b3 ^ b4 (XOR): " << (b3 ^ b4) << endl;
    cout << "~b3      (NOT): " << (~b3) << endl;

    cout << "b3 << 2      : " << (b3 << 2) << endl;
    cout << "b3 >> 2      : " << (b3 >> 2) << endl;


    delete sum_dec;
    delete sum_bs;
    for (int i = 0; i < 4; ++i) {
        delete objects[i];
    }

    return 0;
}