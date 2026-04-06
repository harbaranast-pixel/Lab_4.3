#include "BitString.h"
#include <algorithm>
#include <cstdlib>

using namespace std;

BitString::BitString() : Array(0, 0) {}
BitString::BitString(int size, unsigned char default_val) : Array(size, default_val) {}
void BitString::setElement(int index, unsigned char val) {
	if (val != 0 && val != 1) {
		cerr << "Error: Value for BitString must be 0 or 1" << endl;
		exit(1);
	}
	Array::setElement(index, val);
}

BitString BitString::operator&(const BitString& other) const {
	int max_len = max(current_size, other.current_size);
	BitString res(max_len, 0);
	for (int i = 0; i < max_len; ++i) {
		unsigned char bit1 = (i < current_size) ? arr[i] : 0;
		unsigned char bit2 = (i < other.current_size) ? other.arr[i] : 0;

		res.arr[i] = bit1 & bit2;
	}
	return res;
}

BitString BitString::operator|(const BitString& other) const {
	int max_len = max(current_size, other.current_size);
	BitString res(max_len, 0);

	for (int i = 0; i < max_len; ++i) {
		unsigned char bit1 = (i < current_size) ? arr[i] : 0;
		unsigned char bit2 = (i < other.current_size) ? other.arr[i] : 0;
		res.arr[i] = bit1 | bit2;

	}
	return res;
}

BitString BitString::operator^(const BitString& other) const {
	int max_len = max(current_size, other.current_size);
	BitString res(max_len, 0);
	for (int i = 0; i < max_len; ++i) {
		unsigned char bit1 = (i < current_size) ? arr[i] : 0;
		unsigned char bit2 = (i < other.current_size) ? other.arr[i] : 0;
		res.arr[i] = bit1 ^ bit2;
	}
	return res;
}

BitString BitString::operator~() const {
	BitString res(current_size);
	for (int i = 0; i < current_size; i++)
	{
		res.arr[i] = (arr[i] == 1) ? 0 : 1;
	}
	return res;
}

BitString BitString::operator<<(int shift) const
{
	if (shift < 0)
	{
		cerr << "Error: Shift must be non-negative" << endl;
		exit(1);
	}

	BitString res(current_size, 0);
	if (shift >= current_size) return res;

	for (int i = 0; i < current_size - shift; i++)
	{
		res.arr[i] = arr[i + shift];
	}
	return res;
}

BitString BitString::operator>>(int shift) const {
	if (shift < 0)
	{
		cerr << "Error: Shift must be non-negative" << endl;
		exit(1);
	}

	BitString res(current_size, 0);
	if (shift >= current_size) return res;

	for (int i = shift; i < current_size; i++)
	{
		res.arr[i] = arr[i - shift];
	}
	return res;
}

BitString& BitString::operator=(const BitString& other)
{
	if (this != &other)
	{
		current_size = other.current_size;
		for (int i = 0; i < current_size; i++)
		{
			arr[i] = other.arr[i];
		}
	}
	return *this;
}

Array* BitString::add(const Array* other) const {
	const BitString* bsOther = dynamic_cast<const BitString*>(other);
	if (!bsOther) {
		cerr << "Error: imposible to add objects of different types" << endl;
		exit(1);
	}

	int max_len = max(this->getSize(), bsOther->getSize());
	BitString* res = new BitString(max_len, 0);

	int carry = 0;
	for (int i = 0; i < max_len || carry > 0; ++i) {
		if (i >= res->getSize()) res->setSize(i + 1);
		int v1 = (i < this->getSize()) ? (*this)[i] : 0;
		int v2 = (i < bsOther->getSize()) ? (*bsOther)[i] : 0;

		int sum = v1 + v2 + carry;
		res->setElement(i, sum % 2);
		carry = sum / 2;
	}
	return res;
}

string BitString::toString() const {
	string s = "";
	for (int i = 0; i < current_size; ++i) {
		s += (arr[i] == 1 ? "1" : "0");
	}
	return s;
}
