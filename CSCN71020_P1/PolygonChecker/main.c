#include <stdio.h>
#include <stdbool.h>

#include "main.h"
#include "triangleSolver.h"

int clearInput(void);
int side = 0;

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
    printf_s("Enter the three sides of the triangle: ");

    for (int i = 0; i < 3; i++)
    {
        scanf_s("%d", &triangleSides[i]);
    }

    return triangleSides;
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