#include "matrix.h"
#include <string.h>

void Matrix_mul(double transformMatrix[4][4], double positionMatrix[4]) {
    double temp[4];
    memcpy(positionMatrix, temp, sizeof(double) * 4);
    memset(positionMatrix, 0, sizeof(double) * 4);

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            positionMatrix[j] += transformMatrix[i][j] * temp[i];
        }
    }
}
