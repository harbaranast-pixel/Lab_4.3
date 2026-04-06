#pragma once
#include "Array.h"

class Decimal : public Array
{
public:
    Decimal();
    Decimal(int size, unsigned char default_val = 0);
    virtual ~Decimal() {}
   
    virtual void setElement(int index, unsigned char val) override;

    virtual Array* add(const Array* other) const override;
    virtual string toString() const override;
};