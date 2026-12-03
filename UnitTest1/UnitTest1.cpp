#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#define UNIT_TEST
#include "C:\\Users\\sasab\\source\\repos\\LR12.2B\\LR12.2B\\LR12.2B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTests
{
    TEST_CLASS(FileTests)
    {
    public:
        TEST_METHOD(CheckFileFunctions)
        {
            Student a = {}, b = {}, c = {};
            strcpy_s(a.surname, sizeof(a.surname), "Zhuk"); a.specialty = CS; a.course = 2;
            strcpy_s(b.surname, sizeof(b.surname), "Koval"); b.specialty = INF; b.course = 1;
            strcpy_s(c.surname, sizeof(c.surname), "Bondar"); c.specialty = INF; c.course = 1;

            a.physics = a.math = 5;
            b.physics = 5; b.math = 4;
            c.physics = c.math = 3;

            setThird(a, 5);
            setThird(b, 5);
            setThird(c, 3);

            const char* src = "test.dat";
            const char* empty = "empty.dat";

            remove(src);
            remove(empty);

            ofstream f(src, ios::binary);
            Assert::IsTrue(f.is_open());
            f.write((char*)&a, sizeof(a));
            f.write((char*)&b, sizeof(b));
            f.write((char*)&c, sizeof(c));
            f.close();

            Assert::IsTrue(static_cast<bool>(isExcellent(a) && !isExcellent(b)));

            double p = percentAbove45(src);
            Assert::IsTrue(static_cast<bool>(p > 66.66 && p < 66.67));

            ofstream(empty, ios::binary).close();
            Assert::IsTrue(static_cast<bool>(percentAbove45(empty) == 0));

            remove(empty);
            remove(src);
        }
    };
}
