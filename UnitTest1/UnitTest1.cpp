#include "pch.h"
#include "CppUnitTest.h"
#include "../LAB11.2A/LAB11.2A.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(TestPercentExcellent)
        {
            char testFileName[] = "test_students.dat";

            StudentA s1 = { "Ivanov", 1, COMPUTER_SCIENCE, 5, 5, 5 }; 
            StudentA s2 = { "Petrov", 2, INFORMATICS, 4, 5, 5 };   

            ofstream fout(testFileName, ios::binary);
            fout.write((char*)&s1, sizeof(StudentA));
            fout.write((char*)&s2, sizeof(StudentA));
            fout.close();

            double result = percentExcellent(testFileName);

            Assert::AreEqual(50.0, result, 0.0001);

            remove(testFileName);
        }
	};
}
