#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab.oop.1.2/Lab.oop.1.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestoop12
{
	TEST_CLASS(UnitTestoop12)
	{
	public:

		TEST_METHOD(TestInitValid)
		{
			Date d;
			Assert::IsTrue(d.Init(2024, 2, 29));
			Assert::AreEqual((unsigned int)2024, d.getYear());
			Assert::AreEqual((unsigned int)2, d.getMonth());
			Assert::AreEqual((unsigned int)29, d.getDay());
		}

		TEST_METHOD(TestInitInvalid)
		{
			Date d;
			Assert::IsFalse(d.Init(2023, 2, 29));
			Assert::IsFalse(d.Init(2024, 13, 1));
			Assert::IsFalse(d.Init(2024, 4, 31));
		}

		TEST_METHOD(TestLeapYear)
		{
			Date d;
			d.Init(2000, 1, 1);
			Assert::IsTrue(d.isLeap());
			d.Init(2100, 1, 1);
			Assert::IsFalse(d.isLeap());
		}

		TEST_METHOD(TestAddDays)
		{
			Date d;
			d.Init(2024, 2, 28);
			d.addDays(1);
			Assert::AreEqual((unsigned int)29, d.getDay());
			d.addDays(1);
			Assert::AreEqual((unsigned int)1, d.getDay());
			Assert::AreEqual((unsigned int)3, d.getMonth());
		}

		TEST_METHOD(TestSubDays)
		{
			Date d;
			d.Init(2024, 3, 1);
			d.subDays(1);
			Assert::AreEqual((unsigned int)29, d.getDay());
			Assert::AreEqual((unsigned int)2, d.getMonth());

			d.Init(2024, 1, 1);
			d.subDays(1);
			Assert::AreEqual((unsigned int)31, d.getDay());
			Assert::AreEqual((unsigned int)12, d.getMonth());
			Assert::AreEqual((unsigned int)2023, d.getYear());
		}

		TEST_METHOD(TestStringInit)
		{
			Date d;
			Assert::IsTrue(d.Init("2024.10.10"));
			Assert::AreEqual((unsigned int)2024, d.getYear());
			Assert::IsFalse(d.Init("2024/10/10"));
			Assert::IsFalse(d.Init("abc.def.ghi"));
		}
	};
}