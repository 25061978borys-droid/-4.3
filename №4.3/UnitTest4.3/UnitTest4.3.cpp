#include "pch.h"
#include "CppUnitTest.h"
#include "../Project1/Source.cpp" // Шлях до твого файлу з кодом

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest43
{
	TEST_CLASS(UnitTest43)
	{
	public:

		// 1. Тест базового класу Array (Перевірка індексів)
		TEST_METHOD(TestArrayRangeCheck)
		{
			Array arr(10, 5); // розмір 10, заповнено п'ятірками
			Assert::IsTrue(arr.rangeCheck(0));
			Assert::IsTrue(arr.rangeCheck(9));
			Assert::IsFalse(arr.rangeCheck(10));
			Assert::IsFalse(arr.rangeCheck(-1));
		}

		// 2. Тест класу Fraction (Довга арифметика / додавання в стовпчик)
		TEST_METHOD(TestFractionAddition)
		{
			// Припустимо: 0.0007 + 0.0005 = 0.0012
			Fraction f1(4, '+', 5); // 4 цифри після коми, 5 елементів
			Fraction f2(4, '+', 5);

			f1[4] = 7; // останній розряд
			f2[4] = 5;

			Array res = f1.add(f2);

			// Перевіряємо перенос розряду (carry)
			// 7 + 5 = 12 (2 пишемо, 1 переносимо)
			Assert::AreEqual((int)res[4], 2);
			Assert::AreEqual((int)res[3], 1);
		}

		// 3. Тест класу String (Pascal Style - довжина в 0-му байті)
		TEST_METHOD(TestStringConcatenation)
		{
			String s1("Hi");    // data[0] = 2, data[1]='H', data[2]='i'
			String s2("!");     // data[0] = 1, data[1]='!'

			Array res = s1.add(s2);

			// Перевіряємо нову довжину в нульовому байті
			Assert::AreEqual((int)res[0], 3);

			// Перевіряємо вміст
			Assert::AreEqual((char)res[1], 'H');
			Assert::AreEqual((char)res[2], 'i');
			Assert::AreEqual((char)res[3], '!');
		}

		// 4. Тест на справжній тип об'єкта (RTTI)
		TEST_METHOD(TestPolymorphicType)
		{
			Array* ptr = new String("Test");
			std::string typeName = typeid(*ptr).name();

			// Перевіряємо, чи в назві типу є "String"
			Assert::IsTrue(typeName.find("String") != std::string::npos);

			delete ptr;
		}
	};
}
