#include "matrix.h"
#include <stdio.h>
#include <string.h>

void Matrix_mul(double transformMatrix[4][4], double positionMatrix[4]) {
    double temp[4];
    memcpy(temp, positionMatrix, sizeof(double) * 4);
    memset(positionMatrix, 0, sizeof(double) * 4);

#ifndef RELEASE
    printf("Transform matrix:\n");
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            printf("%f ", transformMatrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    printf("Position matrix:\n");
    for (int i = 0; i < 4; ++i) {
        printf("%f ", positionMatrix[i]);
    }
    printf("\n\n");
#endif

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            positionMatrix[i] += transformMatrix[i][j] * temp[j];
        }
    }

    if (positionMatrix[3] != 0 && positionMatrix[3] != 1) {
        positionMatrix[0] /= positionMatrix[3];
        positionMatrix[1] /= positionMatrix[3];
        positionMatrix[2] /= positionMatrix[3];
    }

#ifndef RELEASE
    printf("Resulting matrix:\n");
    for (int i = 0; i < 4; ++i) {
        printf("%f ", positionMatrix[i]);
    }
    printf("\n\n\n\n");
#endif
}
