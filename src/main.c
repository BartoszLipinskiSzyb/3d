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

double perspectiveMatrix[4][4] = Matrix_IDENTITY;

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

        double m[4][4] = Matrix_IDENTITY;

        // rotation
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

        // transform shift position start
        m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
        m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
        m[2][0] = 0; m[2][1] = 0; m[2][2] = 1;

        m[0][3] = object->transform.translation.x;
        m[1][3] = object->transform.translation.y;
        m[2][3] = object->transform.translation.z;

        Matrix_mul(m, pm);

        // rotate end
        
        // perspective start
        Matrix_mul(perspectiveMatrix, pm);
        // perspective end

        currPoint->screenX = pm[0] + SCREEN_OFFSET_X;
        currPoint->screenY = pm[1] + SCREEN_OFFSET_Y;
        // printf("%f %f %f %f\n", pm[0], pm[1], pm[2], pm[3]);

        // drawPoints(object->points);
        DrawCircle(currPoint->screenX, currPoint->screenY, 2.0f, BLUE);

    }
    // printf("\n");
    drawLines(object->lines);
}

void draw() {
    /* drawPoints(); */
    /* drawLines(); */
}

void setProjectionMatrix() {
    float fovDeg = 20;
    float f = 3.0f; // camera far clipping plane
    float n = 0.1f; // camera near clipping plane
    float S = 1.0f / (tan((fovDeg * PI) / 360.0f));
    perspectiveMatrix[0][0] = S;
    perspectiveMatrix[1][1] = S;
    perspectiveMatrix[2][3] = -1.0f;
    perspectiveMatrix[2][2] = -(f/(f-n));
    perspectiveMatrix[3][2] = -((f*n)/(f-n));
    perspectiveMatrix[3][3] = 0;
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

    AutomationEventList aeList = LoadAutomationEventList(0);
    SetAutomationEventList(&aeList);

    setProjectionMatrix();
    Object3D_setPosition(ob, (Vector3){.x = 0, .y = 0, .z = -3000});
    Object3D_setRotation(ob, (Vector3){.x = 0.1, .y = 0.1, .z = 0.1});
    Vector3 speed = {.x = 0, .y = 0, .z = 10};
    Vector3 angularSpeed = {.x = 0.0f, .y = 0.03, .z = 0.04};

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

            if (ob->transform.translation.z < -100) {
                Object3D_shift(ob, &speed);
            }
            Object3D_rotate(ob, &angularSpeed);
            
            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
