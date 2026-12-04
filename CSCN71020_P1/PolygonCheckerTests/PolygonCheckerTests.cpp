#include "CppUnitTest.h"

extern "C"
{
#include "../PolygonChecker/triangleSolver.h"
//#include "../PolygonChecker/rectanglesolver.h"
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

	};

	// interior angles tests

	TEST_CLASS(TriangleAnglesTests)
	{
	public:
		
        //TA01 - equilateral triangle
        TEST_METHOD(EquilateralTriangleAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(5, 5, 5, angles);

            Assert::AreEqual(1, result);
            Assert::AreEqual(60.0, angles[0], 0.01);
            Assert::AreEqual(60.0, angles[1], 0.01);
            Assert::AreEqual(60.0, angles[2], 0.01);
        }

        //TA02 - isosceles triangle
        TEST_METHOD(IsoscelesTriangleAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(5, 5, 6, angles);

            Assert::AreEqual(1, result);
            Assert::AreEqual(53.13, angles[0], 0.01);
            Assert::AreEqual(53.13, angles[1], 0.01);
            Assert::AreEqual(73.74, angles[2], 0.01);
        }

        //TA03 - right triangle
        TEST_METHOD(RightTriangleAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(3, 4, 5, angles);

            Assert::AreEqual(1, result);
            Assert::AreEqual(36.87, angles[0], 0.01);
            Assert::AreEqual(53.13, angles[1], 0.01);
            Assert::AreEqual(90.0, angles[2], 0.01);
        }

        //TA04 - obtuse triangle
        TEST_METHOD(ObtuseTriangleAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(3, 4, 6, angles);

            Assert::AreEqual(1, result);
            Assert::AreEqual(26.38, angles[0], 0.01);
            Assert::AreEqual(36.34, angles[1], 0.01);
            Assert::AreEqual(117.28, angles[2], 0.01);
        }

        //TA05 - zero side length
        TEST_METHOD(ZeroSideLength)
        {
            double angles[3];

            int result = calculateTriangleAngles(0, 4, 5, angles);

            Assert::AreEqual(0, result);
        }

        //TA06 - negative side length
        TEST_METHOD(NegativeSideLength)
        {
            double angles[3];

            int result = calculateTriangleAngles(-3, 4, 5, angles);

            Assert::AreEqual(0, result);
        }

        //TA07 - invalid triangle inequality
        TEST_METHOD(InvalidTriangleAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(1, 2, 10, angles);

            Assert::AreEqual(0, result);
        }

        //TA08 - degenerate triangle
        TEST_METHOD(DegenerateTriangleAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(1, 2, 3, angles);

            Assert::AreEqual(0, result);
        }

        //TA09 - sum of interior angles to verify three interior angles add up to 180
        TEST_METHOD(SumOfInteriorAngles)
        {
            double angles[3];

            int result = calculateTriangleAngles(4, 5, 6, angles);

            Assert::AreEqual(1, result);

            double sum = angles[0] + angles[1] + angles[2];

            Assert::AreEqual(180.0, sum, 0.01);
        }

	};

	/*four points tests
	TEST_CLASS(FourSidesTest)
	{
	public:

		// FS01 - RegularRectangle
        TEST_METHOD(RegularRectangle)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 4.0f, 0.0f,
                4.0f, 3.0f, 0.0f, 3.0f,
                &perimeter, &area);

            Assert::AreEqual(1, result);
            Assert::AreEqual(14.00, perimeter, 0.01);
            Assert::AreEqual(12.00, area, 0.01);
        }

	};
    */
}
