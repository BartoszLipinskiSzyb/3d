#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "../lib/3dengine_typedefs.h"
#include "../lib/ringbuf.h"
#include "../lib/matrix.h"

static const int window_width = 800;
static const int window_height = 600;

RingBuffer *points;
RingBuffer *renderedPoints;
RingBuffer *lines;

Camera3D camera;

Line *Line_newIdx(RingBuffer *points, int startIdx, int endIdx) {
    Line *l = Line_new((Point*)RingBuffer_get(points, startIdx), (Point*)RingBuffer_get(points, endIdx));
    return l;
}

void drawPoints() {
    for (int i = 0; i < points->length; ++i) {
        Point p = *(Point*)RingBuffer_get(points, i);
        DrawLine(p.x, p.y, p.x + 1, p.y + 1, BLUE);
    }
}

void drawLines() {
    for (int i = 0; i < lines->length; ++i) {
        Line *curr_line  = (Line*)RingBuffer_get(lines, i);
        DrawLine(curr_line->start->x, curr_line->start->y, curr_line->end->x, curr_line->end->y, RED);
    }
}

void renderPoints() {
    for (int pointIdx = 0; pointIdx < points->length; ++pointIdx) {
        Point *currPoint = (Point*)RingBuffer_get(points, pointIdx);
        double *pointMatrix = (double*)currPoint;

        double matrix[4][4] = Matrix_IDENTITY;

        matrix[0][0] = 1.000;
        matrix[1][1] = 1.001;
        matrix[2][2] = 1.000;
        matrix[3][3] = 1.000;

        Matrix_mul(matrix, pointMatrix);
    }
}

void draw() {
    /* drawPoints(); */
    drawLines();
}

#ifndef RELEASE
void testing(){
    /* RingBuffer *rb = RingBuffer_new(8, sizeof(uint32_t)); */
    /* int a = 0x42; */
    /* RingBuffer_push(rb, &a); */
    /* int b = 0x69; */
    /* RingBuffer_push(rb, &b); */
    /* RingBuffer_print(rb); */

    double arr1[4][4] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1},
    };

    double pos[4] = {1, 2, 3, 1};

    Matrix_mul(arr1, pos);

    for (int i = 0; i < 4; ++i){
        printf("%f ", pos[i]);
    }
    printf("\n");

    printf("\nFINISHED TESTING\n");
}
#endif

#define CUBE_POINTS_AMOUNT 8
#define CUBE_LINES_AMOUNT 12
int main() {
#ifndef RELEASE
    testing();
#endif

    Point *cubePoints[] = {
        Point_new(100, 300, 0),
        Point_new(200, 200, 1),
        Point_new(100, 100, 0),
        Point_new(200, 0, 1),
        Point_new(400, 300, 0),
        Point_new(500, 200, 1),
        Point_new(400, 100, 0),
        Point_new(500, 0, 1),
    };

    points = RingBuffer_new(8, sizeof(Point));
    points = RingBuffer_appendArr(points, (void*)cubePoints, CUBE_POINTS_AMOUNT);

    Line *cubeLines[] = {
        Line_newIdx(points, 0, 1),
        Line_newIdx(points, 4, 5),
        Line_newIdx(points, 0, 4),
        Line_newIdx(points, 1, 5),
        Line_newIdx(points, 0, 2),
        Line_newIdx(points, 4, 6),
        Line_newIdx(points, 5, 7),
        Line_newIdx(points, 1, 3),
        Line_newIdx(points, 2, 6),
        Line_newIdx(points, 6, 7),
        Line_newIdx(points, 2, 3),
        Line_newIdx(points, 3, 7),
    };

    lines = RingBuffer_new(1, sizeof(Line));
    lines = RingBuffer_appendArr(lines, (void*)cubeLines, CUBE_LINES_AMOUNT);

    srand(time(NULL));

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "Gierka");

    while (!WindowShouldClose()) {
        BeginDrawing();

            ClearBackground(RAYWHITE);
                
            Point *p = (Point*)RingBuffer_get(points, 0);
            /* ++p->x; */
            /* p->y = pow(2.0, p->x); */
            renderPoints();
            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
