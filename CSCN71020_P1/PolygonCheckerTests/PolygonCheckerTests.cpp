#include "pch.h"
#include "CppUnitTest.h"

extern "C"
{
#include "../PolygonChecker/triangleSolver.h"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PolygonCheckerTests
{
	//triangle classification
	TEST_CLASS(TypeOfTriangle)
	{
	public:

        // analyzeTriangle tests

        TEST_METHOD(Test01_TriangleInequality)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(1, 2, 10),
                "Not a triangle"));
        }

        TEST_METHOD(Test02_EquilateralTriangle)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(5, 5, 5),
                "Equilateral triangle"));
        }

        TEST_METHOD(Test03_IsoscelesFirstTwoEqual)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(5, 5, 3),
                "Isosceles triangle"));
        }

        TEST_METHOD(Test04_IsoscelesFirstAndThirdEqual)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(5, 3, 5),
                "Isosceles triangle"));
        }

        TEST_METHOD(Test05_ScaleneTriangle)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(4, 5, 6),
                "Scalene triangle"));
        }

        TEST_METHOD(Test06_OneSideZero)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(0, 4, 5),
                "Not a triangle"));
        }

        TEST_METHOD(Test07_AllSidesNegative)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(-3, -6, -4),
                "Not a triangle"));
        }

        TEST_METHOD(Test08_OneSideNegative)
        {
            Assert::AreEqual(0, strcmp(
                analyzeTriangle(-2, 4, 5),
                "Not a triangle"));
        }


        // calculateTriangleAngles tests

        TEST_METHOD(Test09_ValidEquilateralTriangle)
        {
            double angles[3];

            Assert::AreEqual(1,
                calculateTriangleAngles(5, 5, 5, angles));
        }

        TEST_METHOD(Test10_ValidIsoscelesTriangle)
        {
            double angles[3];

            Assert::AreEqual(1,
                calculateTriangleAngles(5, 5, 6, angles));
        }

        TEST_METHOD(Test11_ValidScaleneTriangle)
        {
            double angles[3];

            Assert::AreEqual(1,
                calculateTriangleAngles(4, 5, 6, angles));
        }

        TEST_METHOD(Test12_OneSideZero)
        {
            double angles[3];

            Assert::AreEqual(0,
                calculateTriangleAngles(0, 4, 5, angles));
        }

        TEST_METHOD(Test13_OneSideNegative)
        {
            double angles[3];

            Assert::AreEqual(0,
                calculateTriangleAngles(-2, 4, 5, angles));
        }

        TEST_METHOD(Test14_TwoSidesEqualThird)
        {
            double angles[3];

            Assert::AreEqual(0,
                calculateTriangleAngles(2, 3, 5, angles));
        }

        TEST_METHOD(Test15_TwoSidesLessThanThird)
        {
            double angles[3];

            Assert::AreEqual(0,
                calculateTriangleAngles(1, 2, 10, angles));
        }
	};

	// interior angles tests
	TEST_CLASS(TriangleAnglesTests)
	{
	public:
		
		TEST_METHOD(equilateralTriangle)
		{
			double angles[3];

			int result = calculateTriangleAngles(5, 5, 5, angles);

			Assert::AreEqual(1, result);
			Assert::AreEqual(60.0, angles[0], 0.01);
			Assert::AreEqual(60.0, angles[1], 0.01);
			Assert::AreEqual(60.0, angles[2], 0.01);
		}
	};

	/*four points tests
	TEST_CLASS(FourSidesTest)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			
		}
	};
    */
}
