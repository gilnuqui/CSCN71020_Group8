#include "CppUnitTest.h"

extern "C"
{
#include "../PolygonChecker/triangleSolver.h"
#include "../PolygonChecker/rectanglesolver.h"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PolygonCheckerTests
{
	//triangle classification
	TEST_CLASS(TypeOfTriangle)
	{
	public:

        // analyzeTriangle tests

        // TR01 - All sides are equal
        TEST_METHOD(TR01_EquilateralTriangle)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(7, 7, 7), "Equilateral triangle"));
        }

        // TR02 - First and second sides are equal
        TEST_METHOD(TR02_FirstAndSecondEqual)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(5, 5, 3), "Isosceles triangle"));
        }

        // TR03 - First and third sides are equal
        TEST_METHOD(TR03_FirstAndThirdEqual)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(5, 3, 5), "Isosceles triangle"));
        }

        // TR04 - Second and third sides are equal
        TEST_METHOD(TR04_SecondAndThirdEqual)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(3, 5, 5), "Isosceles triangle"));
        }

        // TR05 - Two long and equal sides, thin triangle
        TEST_METHOD(TR05_ThinIsoscelesTriangle)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(15, 15, 2), "Isosceles triangle"));
        }

        // TR06 - Different sides
        TEST_METHOD(TR06_ScaleneTriangle)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(4, 5, 6), "Scalene triangle"));
        }

        // TR07 - One side is zero
        TEST_METHOD(TR07_ZeroSide)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(0, 6, 7), "Not a triangle"));
        }

        // TR08 - One side is negative
        TEST_METHOD(TR08_NegativeSide)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(-2, 6, 7), "Not a triangle"));
        }

        // TR11 - First side is too long
        TEST_METHOD(TR11_NotATriangle)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(10, 1, 2), "Not a triangle"));
        }

        // TR12 - Two sides equal the third
        TEST_METHOD(TR12_TwoSidesEqualThird)
        {
            Assert::AreEqual(0, strcmp(analyzeTriangle(1, 2, 3), "Not a triangle"));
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

    // Four points tests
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

        // FS02 - Square
        TEST_METHOD(Square)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 4.0f, 0.0f,
                4.0f, 4.0f, 0.0f, 4.0f,
                &perimeter, &area);

            Assert::AreEqual(1, result);
            Assert::AreEqual(16.00, perimeter, 0.01);
            Assert::AreEqual(16.00, area, 0.01);
        }

        // FS03 - RotatedSquare
        TEST_METHOD(RotatedSquare)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 2.0f, 2.0f,
                0.0f, 4.0f, -2.0f, 2.0f,
                &perimeter, &area);

            Assert::AreEqual(1, result);
            Assert::AreEqual(11.31, perimeter, 0.01);
            Assert::AreEqual(8.00, area, 0.01);
        }

        // FS04 - NegativeCoordinates
        TEST_METHOD(NegativeCoordinates)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                -5.0f, -4.0f, -1.0f, -4.0f,
                -1.0f, -2.0f, -5.0f, -2.0f,
                &perimeter, &area);

            Assert::AreEqual(1, result);
            Assert::AreEqual(12.00, perimeter, 0.01);
            Assert::AreEqual(8.00, area, 0.01);
        }

        // FS05 - DecimalCoordinates
        TEST_METHOD(DecimalCoordinates)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.5f, 0.5f, 3.0f, 0.5f,
                3.0f, 2.0f, 0.5f, 2.0f,
                &perimeter, &area);

            Assert::AreEqual(1, result);
            Assert::AreEqual(8.00, perimeter, 0.01);
            Assert::AreEqual(3.75, area, 0.01);
        }

        // FS06 - NonRectangularParallelogram
        TEST_METHOD(NonRectangularParallelogram)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 4.0f, 0.0f,
                6.0f, 3.0f, 2.0f, 3.0f,
                &perimeter, &area);

            Assert::AreEqual(0, result);
            Assert::AreEqual(15.21, perimeter, 0.01);
        }

        // FS07 - NonRectangularRhombus
        TEST_METHOD(NonRectangularRhombus)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 5.0f, 0.0f,
                8.0f, 4.0f, 3.0f, 4.0f,
                &perimeter, &area);

            Assert::AreEqual(0, result);
            Assert::AreEqual(20.00, perimeter, 0.01);
        }

        // FS08 - Trapezoid
        TEST_METHOD(Trapezoid)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 6.0f, 0.0f,
                4.0f, 3.0f, 0.0f, 3.0f,
                &perimeter, &area);

            Assert::AreEqual(0, result);
            Assert::AreEqual(16.61, perimeter, 0.01);
        }

        // FS09 - DuplicatePoints
        TEST_METHOD(DuplicatePoints)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 4.0f, 0.0f,
                4.0f, 0.0f, 0.0f, 3.0f,
                &perimeter, &area);

            Assert::AreEqual(0, result);
            Assert::AreEqual(12.00, perimeter, 0.01);
        }

        // FS10 - CollinearPoints
        TEST_METHOD(CollinearPoints)
        {
            double perimeter = 0.0;
            double area = 0.0;

            int result = analyzeFourSides(
                0.0f, 0.0f, 1.0f, 0.0f,
                2.0f, 0.0f, 3.0f, 0.0f,
                &perimeter, &area);

            Assert::AreEqual(0, result);
            Assert::AreEqual(6.00, perimeter, 0.01);
        }
    };
}
