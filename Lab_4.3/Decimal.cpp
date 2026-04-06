#include "Decimal.h"
#include <iostream>
#include <algorithm>

using namespace std;
Decimal::Decimal() : Array(0,0) {}

Decimal::Decimal(int size, unsigned char default_val) : Array(size, default_val) {
  
    if (default_val > 9) {
        cerr << "Error: Decimal digit must be between 0 and 9" << endl;
        exit(1);
    }
}

void Decimal::setElement(int index, unsigned char val) {
    if (val > 9) {
        cerr << "Error: Decimal digit must be between 0 and 9" << endl;
        exit(1);
    }
    Array::setElement(index, val);

}
Array* Decimal::add(const Array* other) const {
    const Decimal* decOther = dynamic_cast<const Decimal*>(other);
    if (!decOther) {
        cerr << "Error: imposible to add objects of different types" << endl; 
        exit(1);
    }

    int max_len = max(this->getSize(), decOther->getSize());
    Decimal* res = new Decimal(max_len, 0);

    int carry = 0; 
    for (int i = 0; i < max_len || carry > 0; ++i) {
        if (i >= res->getSize()) res->setSize(i + 1); 

        int v1 = (i < this->getSize()) ? (*this)[i] : 0;
        int v2 = (i < decOther->getSize()) ? (*decOther)[i] : 0;

        int sum = v1 + v2 + carry;
        res->setElement(i, sum % 10);
        carry = sum / 10;
    }
    return res;
}

string Decimal::toString() const {
    string s = "";
    if (current_size == 0) return "0";
    for (int i = current_size - 1; i >= 0; --i) {
        s += to_string(arr[i]);
    }
    return s;
}