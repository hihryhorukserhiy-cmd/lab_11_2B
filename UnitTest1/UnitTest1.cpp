#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_11_2B/lab_11_2B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			string testFile = "test_students.bin";
			Student* students = new Student[3]
			{
				{"Petrenko", 2, ME, 5, 5, 4},
				{"Kovalenko", 3, MF, 4, 4, 5},
				{"Sidorenko", 1, FI, 5, 4, 3}
			};
			ofstream f(testFile, std::ios::binary | std::ios::trunc);
			for (int i = 0; i < 3; i++) {
				f.write((char*)&students[i], sizeof(Student));
			}
			f.close();
			PrintPrizv(testFile);
			Assert::AreEqual("Petrenko", students[0].prizv);
			delete[] students;





		}
	};
}
