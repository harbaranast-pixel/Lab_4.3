#pragma once
#include <string>
using namespace std;

class Array
{
public:
	static const int Max = 100;
protected:
	unsigned char arr[Max];
	int current_size;
	bool rangeCheck(int index) const;
public:
	Array();
	Array(int size = 0, unsigned char default_val = 0);
	virtual ~Array() {}
	virtual void setElement(int index, unsigned char val);

	unsigned char operator[](int index) const;

	int getSize() const { return current_size; }
	void setSize(int newSize);

	virtual string toString() const;
	operator string() const { return toString(); } 

	virtual Array* add(const Array* other) const;
	friend ostream& operator<<(ostream& os, const Array& obj) {
		os << obj.toString();
		return os;
	}
};
