#include "Array.h"
#include <iostream>
#include <cstdlib>

using namespace std;
Array::Array()
{
	setElement(0, 0);
	setSize(0);
}

Array::Array(int size, unsigned char default_val) {
	current_size = 0;

	setSize(size);

	for (int i = 0; i < current_size; ++i) {
		setElement(i, default_val);
	}
}

bool Array::rangeCheck(int index) const {
	return index >= 0 && index < current_size;
}

void Array::setElement(int index, unsigned char val)
{
	if (!rangeCheck(index))
	{
		cerr << "Error: Index doesn't fit into the boundries" << endl;
		exit(1);
	}
	arr[index] = val;
}

unsigned char Array::operator[](int index) const
{
	if (!rangeCheck(index))
	{
		cerr << "Error:index doesn't fit into the array" << endl;
		exit(1);
	}
	return arr[index];
}

void Array::setSize(int newSize) {
	if (newSize < 0 || newSize > Max) {
		cerr << "Error: size of array is forbiden" << endl;
		exit(1);
	}
	for (int i = current_size; i < newSize; ++i) {
		arr[i] = 0;
	}
	current_size = newSize;
}

Array* Array::add(const Array* other) const {
	int newSize = max(this->getSize(), other->getSize());
	Array* res = new Array(newSize);
	for (int i = 0; i < newSize; ++i) {
		unsigned char v1 = (i < this->getSize()) ? arr[i] : 0;
		unsigned char v2 = (i < other->getSize()) ? other->arr[i] : 0;
		res->setElement(i, v1 + v2);
	}
	return res;
}

string Array::toString() const {
	string s = "";
	for (int i = 0; i < current_size; ++i) {
		s += to_string(arr[i]);
	}
	return s;
}
