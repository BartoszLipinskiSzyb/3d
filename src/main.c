#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "../lib/3dengine_typedefs.h"
#include "../lib/ringbuf.h"
#include "../lib/matrix.h"

static const int window_width = 800;
static const int window_height = 600;

RingBuffer *pointsWorldSpace;
RingBuffer *pointsScreenSpace;
RingBuffer *renderedPoints;
RingBuffer *lines;
RingBuffer *objects;

Camera3D camera;

Line *Line_newIdx(RingBuffer *points, int startIdx, int endIdx) {
    Line *l = Line_new((Point*)RingBuffer_get(points, startIdx), (Point*)RingBuffer_get(points, endIdx));
    return l;
}

void drawPoints(RingBuffer *points) {
    for (int i = 0; i < points->length; ++i) {
        Point p = *(Point*)RingBuffer_get(points, i);
        DrawLine(p.x, p.y, p.x + 1, p.y + 1, BLUE);
    }
}

void drawLines(RingBuffer *lines) {
    for (int i = 0; i < lines->length; ++i) {
        Line *curr_line  = (Line*)RingBuffer_get(lines, i);
        DrawLine(curr_line->start->x, curr_line->start->y, curr_line->end->x, curr_line->end->y, RED);
    }
}

void renderObject(Object3D *object) {
#ifndef RELEASE
    printf("Rendering object %s\n", object->id);
#endif
    for (int pointIdx = 0; pointIdx < object->points->length; ++pointIdx) {
        Point *currPoint = (Point*)RingBuffer_get(object->points, pointIdx);
        double pointMatrix[4];
        memcpy(pointMatrix, currPoint, sizeof(double) * 4);

        double matrix[4][4] = Matrix_IDENTITY;

        matrix[0][3] = 0;
        matrix[1][3] = 0;
        matrix[2][3] = 0;

        Matrix_mul(matrix, pointMatrix);

        drawPoints(object->points);
        drawLines(object->lines);

        // divide all components by w (normalize vector)
        /* for (int i = 0; i < 3; ++i) { */
        /*     pointMatrix[i] /= pointMatrix[3]; */
        /* } */
    }
}

void draw() {
    /* drawPoints(); */
    /* drawLines(); */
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

    pointsWorldSpace = RingBuffer_new(8, sizeof(Point));
    pointsWorldSpace = RingBuffer_appendArr(pointsWorldSpace, (void*)cubePoints, CUBE_POINTS_AMOUNT);

    Line *cubeLines[] = {
        Line_newIdx(pointsWorldSpace, 0, 1),
        Line_newIdx(pointsWorldSpace, 4, 5),
        Line_newIdx(pointsWorldSpace, 0, 4),
        Line_newIdx(pointsWorldSpace, 1, 5),
        Line_newIdx(pointsWorldSpace, 0, 2),
        Line_newIdx(pointsWorldSpace, 4, 6),
        Line_newIdx(pointsWorldSpace, 5, 7),
        Line_newIdx(pointsWorldSpace, 1, 3),
        Line_newIdx(pointsWorldSpace, 2, 6),
        Line_newIdx(pointsWorldSpace, 6, 7),
        Line_newIdx(pointsWorldSpace, 2, 3),
        Line_newIdx(pointsWorldSpace, 3, 7),
    };

    lines = RingBuffer_new(1, sizeof(Line));
    lines = RingBuffer_appendArr(lines, (void*)cubeLines, CUBE_LINES_AMOUNT);

    Object3D *cube3D;
    cube3D = Object3D_new(pointsWorldSpace, lines, "cube");

    objects = RingBuffer_new(1, sizeof(Object3D));
    RingBuffer_push(objects, (void*)cube3D);

    srand(time(NULL));

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "Gierka");

    while (!WindowShouldClose()) {
        BeginDrawing();

            ClearBackground(RAYWHITE);
                
            Point *p = (Point*)RingBuffer_get(pointsWorldSpace, 0);
            /* ++p->x; */
            /* p->y = pow(2.0, p->x); */
            for (int i = 0; i < objects->length; ++i) {
                renderObject((Object3D*)RingBuffer_get(objects, i));
            }
            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
