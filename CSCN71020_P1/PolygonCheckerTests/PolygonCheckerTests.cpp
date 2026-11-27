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

		TEST_METHOD(TestMethod1)
		{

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

	//four points tests
	TEST_CLASS(FourSidesTest)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			
		}
	};
}
