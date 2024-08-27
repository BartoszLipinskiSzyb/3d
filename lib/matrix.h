#ifndef MATRIX_H
#define MATRIX_H

#include <stdlib.h>

#define Matrix_IDENTITY { {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}, };

#define Matrix_ROTATION { {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}, };

void Matrix_mul(double transformMatrix[4][4], double positionMatrix[4]);

#endif
