#include <stdio.h>
#include <stdbool.h>

#include "main.h"
#include "triangleSolver.h"
#include"rectanglesolver.h"

int clearInput(void);
int side = 0;

int clearInput(void);
void getRectanglePoints(float pts[4][2]);


int main()
{
    bool continueProgram = true;

    while (continueProgram)
    {
        printWelcome();

        int shapeChoice = printShapeMenu();

        switch (shapeChoice)
        {
        case 1:

            printf_s("Triangle selected.\n");

            int triangleSides[3] = { 0, 0, 0 };
            int* triangleSidesPtr = getTriangleSides(triangleSides);
            if (triangleSidesPtr == NULL)
            {
                continueProgram = false;
                break;
            }
            char* result = analyzeTriangle(
                triangleSidesPtr[0],
                triangleSidesPtr[1],
                triangleSidesPtr[2]);

            printf_s("%s\n", result);

            // used for storing three calculated angles
            double angles[3];

            // calculate angles
            if (calculateTriangleAngles(
                triangleSidesPtr[0],
                triangleSidesPtr[1],
                triangleSidesPtr[2], angles))
            {
                printf("\nInterior angles of the triangle are:\n");
                printf("Angle A: %.2f\n", angles[0]);
                printf("Angle B: %.2f\n", angles[1]);
                printf("Angle C: %.2f\n", angles[2]);
            }
            else
            {
                printf("Invalid triangle sides.\n");
            }

            break;

        case 2:
        {
            printf_s("Rectangle selected.\n");

            float pts[4][2] = { 0 };
            getRectanglePoints(pts);

            double perimeter = 0.0;
            double area = 0.0;

            int isRectangle = analyzeFourSides(
                pts[0][0], pts[0][1],
                pts[1][0], pts[1][1],
                pts[2][0], pts[2][1],
                pts[3][0], pts[3][1],
                &perimeter, &area);

            printf_s("Perimeter: %.2f\n", perimeter);

            if (isRectangle)
            {
                printf_s("The points form a rectangle.\n");
                printf_s("Area: %.2f\n", area);
            }
            else
            {
                printf_s("The points do not form a rectangle.\n");
            }

            break;
        }

        case 0:

            continueProgram = false;
            break;

        default:

            printf_s("Invalid value entered.\n");
            break;
        }
    }

    return 0;
}

void printWelcome()
{
    printf_s("\n");
    printf_s(" **********************\n");
    printf_s("**     Welcome to     **\n");
    printf_s("**   Polygon Checker  **\n");
    printf_s(" **********************\n");
}

int printShapeMenu()
{
    printf_s("1. Triangle\n");
    printf_s("2. Rectangle\n");
    printf_s("0. Exit\n");

    int shapeChoice;

    printf_s("Enter number: ");

    int result = scanf_s("%d", &shapeChoice);

    if (result == EOF)
    {
        return 0;
    }

    int validInput = clearInput();

    // to check if the input is invalid
    if (result != 1 || validInput == 0)
    {
        return -1;
    }

    return shapeChoice;
}

int* getTriangleSides(int* triangleSides)
{
    printf_s("Enter the three sides of the triangle: \n");

    for (int i = 0; i < 3; i++)
    {
        int valid = 0;

        while (valid == 0)
        {
            printf_s("Side %d: ", i + 1);

            int result = scanf_s("%d", &triangleSides[i]);

            if (result == EOF)
            {
                return NULL;
            }

            int clean = clearInput();

            // check if the side is a positive integer
            if (result == 1 && clean == 1 && triangleSides[i] > 0)
            {
                valid = 1;
            }
            else
            {
                printf_s("Invalid input. Please enter a positive integer.\n");
            }
        }
    }

    return triangleSides;
}

void getRectanglePoints(float pts[4][2])
{
    for (int i = 0; i < 4; i++)
    {
        int valid = 0;

        while (!valid)
        {
            printf_s("Enter x and y for point %d : ", i + 1);

            int count = scanf_s("%f %f", &pts[i][0], &pts[i][1]);

            if (count == EOF)
            {
                return;
            }

            int clean = clearInput();

            if (count == 2 && clean)
            {
                valid = 1;
            }
            else
            {
                printf_s("Invalid input. Please enter two numbers.\n");
            }
        }
    }
}

int clearInput(void)
{
    char c;
    int validInput = 1;

    while (scanf_s("%c", &c, 1u) == 1 && c != '\n')
    {
        if (c != ' ')
        {
            validInput = 0;
        }
    }

    return validInput;
}