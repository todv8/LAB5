#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\main\source\repos\LAB 5 oipz\LAB 5 oipz\funcsolver.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    TEST_CLASS(computeY_Tests)
    {
    public:

        TEST_METHOD(computeY_xNegative_nSmall_ReturnsZero)
        {
            ld x = -1.0;
            int n = 2;
            ld expected = 0.0;
            ld actual = computeY(x, n);

            Assert::AreEqual((double)expected, (double)actual, 0.000001);
        }


        TEST_METHOD(computeY_xNegative_Calculation)
        {
            ld x = -2.0;
            int n = 4;
            ld expected = -1.666666666;
            ld actual = computeY(x, n);
            Assert::AreEqual((double)expected, (double)actual, 0.00001);
        }


        TEST_METHOD(computeY_xPositive_Calculation)
        {
            ld x = 1.0;
            int n = 2;
            ld expected = 1.5;
            ld actual = computeY(x, n);
            Assert::AreEqual((double)expected, (double)actual, 0.00001);
        }
    };

    TEST_CLASS(checkValidParams_Tests)
    {
    public:

        TEST_METHOD(checkValidParams_ValidN_NoException)
        {
            int n = 5;
            try {
                checkValidParams(n);
                Assert::IsTrue(true);
            }
            catch (...) {
                Assert::Fail(L"Exception was thrown incorrectly");
            }
        }


        TEST_METHOD(checkValidParams_InvalidN_ExceptionThrown)
        {
            int n = 0;
            try {
                checkValidParams(n);
                Assert::Fail(L"Exception was NOT thrown");
            }
            catch (const char* msg) {

                Assert::IsTrue(true);
            }
            catch (...) {
                Assert::Fail(L"Wrong exception type");
            }
        }
    };
}