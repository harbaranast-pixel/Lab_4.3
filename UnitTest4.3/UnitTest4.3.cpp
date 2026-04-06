#include "pch.h"
#include "CppUnitTest.h"
#include <typeinfo>
#include <string>
#include "../Lab_4.3/Array.h"
#include "../Lab_4.3/Array.cpp"
#include "../Lab_4.3/Decimal.h"
#include "../Lab_4.3/Decimal.cpp"
#include "../Lab_4.3/BitString.h"
#include "../Lab_4.3/BitString.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest43
{
	TEST_CLASS(UnitTest43)
	{
	public:

		TEST_METHOD(TestDecimalPolymorphicAddition)
		{
			
			Decimal dec1(2);
			dec1.setElement(0, 5);
			dec1.setElement(1, 9);

			Decimal dec2(1);
			dec2.setElement(0, 7);

			Array* basePtr1 = &dec1;
			Array* basePtr2 = &dec2;

			Array* result = basePtr1->add(basePtr2);

			string expected = "102";
			string actual = result->toString();

			Assert::AreEqual(expected, actual);

			delete result;
		}

		TEST_METHOD(TestBitStringPolymorphicAddition)
		{
			BitString bs1(2);
			bs1.setElement(0, 1);
			bs1.setElement(1, 1);

			BitString bs2(2);
			bs2.setElement(0, 1);
			bs2.setElement(1, 0);

			Array* basePtr1 = &bs1;
			Array* basePtr2 = &bs2;

			Array* result = basePtr1->add(basePtr2);

			string expected = "001";
			string actual = result->toString();

			Assert::AreEqual(expected, actual);

			delete result;
		}

		TEST_METHOD(TestDynamicTypeIdentificationRTTI)
		{
			Array* polymorphicArray = new Decimal(5);

			bool isDecimal = (typeid(*polymorphicArray) == typeid(Decimal));
			bool isBitString = (typeid(*polymorphicArray) == typeid(BitString));

			Assert::IsTrue(isDecimal);
			Assert::IsFalse(isBitString);

			delete polymorphicArray;
		}
	};
}