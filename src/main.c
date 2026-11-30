#include <math.h>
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

#define SCREEN_OFFSET_X 300
#define SCREEN_OFFSET_Y 300

void drawPoints(RingBuffer *points) {
    for (int i = 0; i < points->length; ++i) {
        Point p = *(Point*)RingBuffer_get(points, i);
        DrawLine(p.x, p.y, p.x + 1, p.y + 1, BLUE);
    }
}

void drawLines(RingBuffer *lines) {
    for (int i = 0; i < lines->length; ++i) {
        Line *curr_line  = (Line*)RingBuffer_get(lines, i);
        DrawLine(curr_line->start->screenX, curr_line->start->screenY, curr_line->end->screenX, curr_line->end->screenY, RED);
    }
}

void renderObject(Object3D *object) {
#ifndef RELEASE
    printf("Rendering object %s\n", object->id);
#endif
    for (int pointIdx = 0; pointIdx < object->points->length; ++pointIdx) {
        Point *currPoint = (Point*)RingBuffer_get(object->points, pointIdx);
        double pm[4]; // point matrix
        memcpy(pm, currPoint, sizeof(double) * 4);

        // transform shift position start
        double m[4][4] = Matrix_IDENTITY;

        m[0][3] = object->transform.translation.x;
        m[1][3] = object->transform.translation.y;
        m[2][3] = object->transform.translation.z;

        Matrix_mul(m, pm);

        // rotate start
        m[0][3] = 0;
        m[1][3] = 0;
        m[2][3] = 0;
        // now we have identity matrix
        
        Quaternion r = object->transform.rotation;
        double cx = cos(r.x);
        double cy = cos(r.y);
        double cz = cos(r.z);
        double sx = sin(r.x);
        double sy = sin(r.y);
        double sz = sin(r.z);
        
        m[0][0] = cz*cy; m[0][1] = cz*sy*sx-sz*cx; m[0][2] = cz*sy*cx;
        m[1][0] = sz*cy; m[1][1] = sz*sy*sx+cz*cx; m[1][2] = sz*sy*cx-cz*sx;
        m[2][0] = -sy;   m[2][1] = cy*sx;          m[2][2] = cy*cx;

        Matrix_mul(m, pm);
        // rotate end

        currPoint->screenX = pm[0] + SCREEN_OFFSET_X;
        currPoint->screenY = pm[1] + SCREEN_OFFSET_Y;

        // drawPoints(object->points);
        DrawCircle(currPoint->screenX, currPoint->screenY, 2.0f, BLUE);

    }
    drawLines(object->lines);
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
        Point_new(-50, -50, -50),
        Point_new( 50, -50, -50),
        Point_new( 50,  50, -50),
        Point_new(-50,  50, -50),
        Point_new(-50, -50,  50),
        Point_new( 50, -50,  50),
        Point_new( 50,  50,  50),
        Point_new(-50,  50,  50),
    };

    pointsWorldSpace = RingBuffer_new(8, sizeof(Point));
    pointsWorldSpace = RingBuffer_appendArr(pointsWorldSpace, (void*)cubePoints, CUBE_POINTS_AMOUNT);

    Line *cubeLines[] = {
        Line_newIdx(pointsWorldSpace, 0, 1),
        Line_newIdx(pointsWorldSpace, 1, 2),
        Line_newIdx(pointsWorldSpace, 2, 3),
        Line_newIdx(pointsWorldSpace, 3, 0),
        Line_newIdx(pointsWorldSpace, 4, 5),
        Line_newIdx(pointsWorldSpace, 5, 6),
        Line_newIdx(pointsWorldSpace, 6, 7),
        Line_newIdx(pointsWorldSpace, 7, 4),
        Line_newIdx(pointsWorldSpace, 0, 4),
        Line_newIdx(pointsWorldSpace, 1, 5),
        Line_newIdx(pointsWorldSpace, 2, 6),
        Line_newIdx(pointsWorldSpace, 3, 7),
    };

    lines = RingBuffer_new(1, sizeof(Line));
    lines = RingBuffer_appendArr(lines, (void*)cubeLines, CUBE_LINES_AMOUNT);

    RingBuffer_print(lines);

    Object3D *cube3D;
    cube3D = Object3D_new(pointsWorldSpace, lines, "cube");

    RingBuffer_print(cube3D->lines);
    objects = RingBuffer_new(1, sizeof(Object3D));
    RingBuffer_push(objects, (void*)cube3D);

    Object3D* ob = Object3D_getById(objects, "cube");

    srand(time(NULL));

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "Gierka");

    while (!WindowShouldClose()) {
        BeginDrawing();

            ClearBackground(RAYWHITE);
                
            /* ++p->x; */
            /* p->y = pow(2.0, p->x); */
            for (int i = 0; i < objects->length; ++i) {
                Object3D* o = (Object3D*)RingBuffer_get(objects, i);
                if (o->needsUpdate) {
                    renderObject(o);
                    o->needsUpdate = false;
                }
                drawPoints(o->points);
                drawLines(o->lines);
            }

            ob->transform.rotation.x += 0.04;
            ob->transform.rotation.y += 0.04;
            ob->needsUpdate = true;
            
            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
