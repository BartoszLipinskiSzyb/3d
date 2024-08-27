#include <stdlib.h>

double Matrix_TRANSLATION[4][4] = {
    {1, 0, 0, 0},
    {0, 1, 0, 0},
    {0, 0, 1, 0},
    {0, 0, 0, 1},
};

double Matrix_ROTATION[4][4] = {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 1, 0},
    {0, 0, 0, 1},
};

void Matrix_mul(double transformMatrix[4][4], double positionMatrix[4]);
