#pragma once
#include "Array.h"
#include <iostream>
using namespace std;

class BitString : public Array
{
public:
    BitString();
    BitString(int size, unsigned char default_val = 0);
    virtual void setElement(int index, unsigned char val) override;

    virtual Array* add(const Array* other) const override;
    virtual string toString() const override;

    BitString operator&(const BitString& other) const;
    BitString operator|(const BitString& other) const;
    BitString operator^(const BitString& other) const;
    BitString operator~() const;
    BitString operator<<(int shift) const;
    BitString operator>>(int shift) const;
    BitString& operator=(const BitString& other);
};

