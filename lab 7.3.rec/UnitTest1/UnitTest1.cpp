#define UNIT_TESTING
#include "pch.h"
#include "CppUnitTest.h"
#include "..\lab 7.3.rec\lab 7.3.rec.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest12Rec
{
    TEST_CLASS(UnitTest12Rec)
    {
    public:

        TEST_METHOD(TestFindFirstRowWithPositiveRec)
        {
            int rows = 3;
            int cols = 3;
            int** A = new int* [rows];
            for (int i = 0; i < rows; i++)
                A[i] = new int[cols];

            A[0][0] = 0;  A[0][1] = -1; A[0][2] = 0;
            A[1][0] = 0;  A[1][1] = 0;  A[1][2] = 0;
            A[2][0] = -3; A[2][1] = 5;  A[2][2] = -2;

            int result = FindFirstRowWithPositive(A, rows, cols);

            Assert::AreEqual(2, result);

            for (int i = 0; i < rows; i++)
                delete[] A[i];
            delete[] A;
        }
    };
}