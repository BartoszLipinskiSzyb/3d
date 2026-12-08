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

RingBuffer *pointsCube;
RingBuffer *pointsPyramid;
RingBuffer *linesCube;
RingBuffer *linesPyramid;
RingBuffer *objects;

double perspectiveMatrix[4][4] = Matrix_IDENTITY;

int SCREEN_OFFSET_X = 300;
int SCREEN_OFFSET_Y = 300;

#define CROSSHAIR_LENGTH 20
#define MOVEMENT_SPEED 5.0f
#define ROTATION_SPEED 0.05f

#define SPHERE_RADIUS 50.0f
#define SPHERE_STACKS 24    /* podział od bieguna do bieguna */
#define SPHERE_SLICES 48    /* podział dookoła */
#define SPHERE_PI 3.14159265f

RingBuffer *pointsSphere, *linesSphere;

static void addPoint(float x, float y, float z) {
    Point *p = Point_new(x, y, z);
    pointsSphere = RingBuffer_push(pointsSphere, p);
}

static void addLine(int a, int b) {
    Line *l = Line_newIdx(pointsSphere, a, b);
    linesSphere = RingBuffer_push(linesSphere, l);
}

void createSphere(void) {
    int pointCount = (SPHERE_STACKS - 1) * SPHERE_SLICES + 2;
    int lineCount = (2 * SPHERE_STACKS - 1) * SPHERE_SLICES;

    pointsSphere = RingBuffer_new(pointCount, sizeof(Point));
    linesSphere = RingBuffer_new(lineCount, sizeof(Line));

    /* punkty: biegun, kolejne pierścienie, drugi biegun */
    addPoint(0, 0, -SPHERE_RADIUS);
    for (int i = 1; i < SPHERE_STACKS; ++i) {
        float phi = SPHERE_PI * i / SPHERE_STACKS;
        float r = SPHERE_RADIUS * sinf(phi);
        float z = -SPHERE_RADIUS * cosf(phi);
        for (int j = 0; j < SPHERE_SLICES; ++j) {
            float theta = 2 * SPHERE_PI * j / SPHERE_SLICES;
            addPoint(r * cosf(theta), r * sinf(theta), z);
        }
    }
    addPoint(0, 0, SPHERE_RADIUS);

    int top = pointCount - 1;
    int last = 1 + (SPHERE_STACKS - 2) * SPHERE_SLICES;

    for (int j = 0; j < SPHERE_SLICES; ++j) {
        int next = (j + 1) % SPHERE_SLICES;

        addLine(0, 1 + j);          /* od pierwszego bieguna */
        addLine(last + j, top);     /* do drugiego bieguna */

        for (int i = 0; i < SPHERE_STACKS - 1; ++i) {
            int cur = 1 + i * SPHERE_SLICES + j;
            addLine(cur, 1 + i * SPHERE_SLICES + next);   /* równoleżnik */
            if (i < SPHERE_STACKS - 2)
                addLine(cur, cur + SPHERE_SLICES);        /* południk */
        }
    }

    Object3D *sphere = Object3D_new(pointsSphere, linesSphere, "sphere");
    objects = RingBuffer_push(objects, sphere);
    Object3D_setPosition(sphere, (Vector3){0, 0, -200});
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
        
        m[0][0] = cy*cz;          m[0][1] = -cy*sz;         m[0][2] = sy;
        m[1][0] = cx*sz+sx*sy*cz; m[1][1] = cx*cz-sx*sy*sz; m[1][2] = -sx*cy;
        m[2][0] = sx*sz-cx*sy*cz; m[2][1] = sx*cz+cx*sy*sz; m[2][2] = cx*cy;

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

void renderCameraInfo(CameraProp *c) {
    DrawText(TextFormat("fov: %f\nf: %f\nn: %f", c->fov, c->f, c->n), 0, 0, 20, RED);
}

void drawHUD() {
    DrawLine(SCREEN_OFFSET_X - CROSSHAIR_LENGTH, SCREEN_OFFSET_Y, SCREEN_OFFSET_X + CROSSHAIR_LENGTH, SCREEN_OFFSET_Y, BLACK);
    DrawLine(SCREEN_OFFSET_X, SCREEN_OFFSET_Y - CROSSHAIR_LENGTH, SCREEN_OFFSET_X, SCREEN_OFFSET_Y + CROSSHAIR_LENGTH, BLACK);
}

void setProjectionMatrix(CameraProp *c) {
    float S = 1.0f / (tan((c->fov * PI) / 360.0f));
    perspectiveMatrix[0][0] = S;
    perspectiveMatrix[1][1] = S;
    perspectiveMatrix[2][3] = -1.0f;
    perspectiveMatrix[2][2] = -(c->f/(c->f-c->n));
    perspectiveMatrix[3][2] = -((c->f*c->n)/(c->f-c->n));
    perspectiveMatrix[3][3] = 0;
}

typedef enum {
    KEYBINDING_SET,         // joystick input
    KEYBINDING_INCREMENT,   // slider input
    KEYBINDING_EXECUTE      // executing value as void function
} KeyBindingType;

typedef struct keyBinding {
    const char *id;
    KeyboardKey keyUp;
    KeyboardKey keyDown;
    void* value;
    float defaultValue;
    float increment;
    KeyBindingType type;
} KeyBinding;

RingBuffer* keyBindings;
void executeKeyBindings() {
    for (int i = 0; i < keyBindings->length; ++i) {
        KeyBinding* bind = (KeyBinding*)RingBuffer_get(keyBindings, i);

        if (bind->type == KEYBINDING_EXECUTE) {
            if (IsKeyDown(bind->keyUp)) {
                ((void(*)())bind->value)();
            }
            continue;
        }

        if (IsKeyDown(bind->keyUp)) {
            if (bind->type == KEYBINDING_INCREMENT) {
                *((float*)(bind->value)) += bind->increment;
            } else if (bind->type == KEYBINDING_SET) {
                *((float*)(bind->value)) = bind->increment;
            }
        } else if (IsKeyDown(bind->keyDown)) {
            if (bind->type == KEYBINDING_INCREMENT) {
                *((float*)(bind->value)) += -bind->increment;
            } else if (bind->type == KEYBINDING_SET) {
                *((float*)(bind->value)) = -bind->increment;
            }
        } else {
            if (bind->type == KEYBINDING_SET) {
                *((float*)(bind->value)) = bind->defaultValue;
            }
        }
    }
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

void test() {
    // DrawCircle(300, 300, 20, GREEN);
    printf("Działa!");
}

#define CUBE_POINTS_AMOUNT 8
#define CUBE_LINES_AMOUNT 12

#define COUNT(x) sizeof(x)/sizeof(x[0])

void createCube() {
    pointsCube = RingBuffer_new(CUBE_POINTS_AMOUNT, sizeof(Point));
    linesCube = RingBuffer_new(CUBE_LINES_AMOUNT, sizeof(Line));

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

    pointsCube = RingBuffer_appendArr(pointsCube, (void**)cubePoints, COUNT(cubePoints));

    Line *cubeLines[] = {
        Line_newIdx(pointsCube, 0, 1),
        Line_newIdx(pointsCube, 1, 2),
        Line_newIdx(pointsCube, 2, 3),
        Line_newIdx(pointsCube, 3, 0),
        Line_newIdx(pointsCube, 4, 5),
        Line_newIdx(pointsCube, 5, 6),
        Line_newIdx(pointsCube, 6, 7),
        Line_newIdx(pointsCube, 7, 4),
        Line_newIdx(pointsCube, 0, 4),
        Line_newIdx(pointsCube, 1, 5),
        Line_newIdx(pointsCube, 2, 6),
        Line_newIdx(pointsCube, 3, 7),
    };

    linesCube = RingBuffer_appendArr(linesCube, (void**)cubeLines, COUNT(cubeLines));

    Object3D* cube = Object3D_new(pointsCube, linesCube, "cube");
    objects = RingBuffer_push(objects, cube);

    Object3D_setPosition(cube, (Vector3){.x = 100, .y = 0, .z = -130});
    Object3D_setRotation(cube, (Vector3){.x = 0, .y = 0, .z = 0});
}

void createPyramid() {
    pointsPyramid = RingBuffer_new(1, sizeof(Point));
    linesPyramid = RingBuffer_new(1, sizeof(Line));

    Point *pyramidPoints[] = {
        Point_new(-25, -25, -15),
        Point_new(-25,  25, -15),
        Point_new( 25,  25, -15),
        Point_new( 25, -25, -15),
        Point_new(  0,   0,  15),
    };

    pointsPyramid = RingBuffer_appendArr(pointsPyramid, (void**)pyramidPoints, COUNT(pyramidPoints));

    Line *pyramidLines[] = {
        Line_newIdx(pointsPyramid, 0, 1),
        Line_newIdx(pointsPyramid, 1, 2),
        Line_newIdx(pointsPyramid, 2, 3),
        Line_newIdx(pointsPyramid, 3, 0),
        Line_newIdx(pointsPyramid, 0, 4),
        Line_newIdx(pointsPyramid, 1, 4),
        Line_newIdx(pointsPyramid, 2, 4),
        Line_newIdx(pointsPyramid, 3, 4),
    };

    linesPyramid = RingBuffer_appendArr(linesPyramid, (void**)pyramidLines, COUNT(pyramidLines));

    Object3D* pyramid = Object3D_new(pointsPyramid, linesPyramid, "pyramid");
    objects = RingBuffer_push(objects, pyramid);

    Object3D_setPosition(pyramid, (Vector3){-100, 0, -200});
    Object3D_setAngularSpeed(pyramid, (Vector3){0, 0.01f, 0});
}

int main() {
#ifndef RELEASE
    testing();
#endif
    objects = RingBuffer_new(1, sizeof(Object3D));
    createCube();
    createPyramid();
    createSphere();

    srand(time(NULL));
    // Object3D* ob = RingBuffer_get(objects, rand() % objects->length);
    Object3D* ob = Object3D_getById(objects, "sphere");

    SetTargetFPS(60);
    InitWindow(window_width, window_height, "Gierka");

    // AutomationEventList aeList = LoadAutomationEventList(0);
    // SetAutomationEventList(&aeList);
    // StartAutomationEventRecording();

    CameraProp camera = {.f = 20.0f, .n = 0.1f, .fov = PI};
    setProjectionMatrix(&camera);

    keyBindings = RingBuffer_new(8, sizeof(KeyBinding));

    KeyBinding bindings[] = {
        (KeyBinding){.keyUp = KEY_UP, .keyDown = KEY_DOWN, .value = &(ob->angularSpeed.x), .increment = ROTATION_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f},
        (KeyBinding){.keyUp = KEY_RIGHT, .keyDown = KEY_LEFT, .value = &(ob->angularSpeed.y), .increment = ROTATION_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f},
        (KeyBinding){.keyUp = KEY_PAGE_DOWN, .keyDown = KEY_PAGE_UP, .value = &(ob->angularSpeed.z), .increment = ROTATION_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f},
        (KeyBinding){.keyUp = KEY_L, .keyDown = KEY_H, .value = &(ob->speed.x), .increment = MOVEMENT_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f},
        (KeyBinding){.keyUp = KEY_J, .keyDown = KEY_K, .value = &(ob->speed.y), .increment = MOVEMENT_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f},
        (KeyBinding){.keyUp = KEY_N, .keyDown = KEY_M, .value = &(ob->speed.z), .increment = MOVEMENT_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f},
        (KeyBinding){.keyUp = KEY_ZERO, .value = test, .type = KEYBINDING_EXECUTE},
        (KeyBinding){.keyUp = KEY_Q, .keyDown = KEY_A, .value = &(camera.fov), .increment = 0.1f, .type = KEYBINDING_INCREMENT},
    };
    RingBuffer_appendArrCopy(keyBindings, bindings, sizeof(bindings));

    while (!WindowShouldClose()) {
        SCREEN_OFFSET_X = GetRenderWidth() / 2;
        SCREEN_OFFSET_Y = GetRenderHeight() / 2;

        BeginDrawing();
            // if (IsKeyDown(KEY_ZERO)) {
            //     ob->transform.translation = (Vector3){0};
            //     ob->transform.translation.z = -130;
            //     ob->transform.rotation = (Quaternion){0};
            // }

            // TODO skip execute key bindings when no key was pressed
            executeKeyBindings();
            setProjectionMatrix(&camera);

            ClearBackground(RAYWHITE);

            drawHUD();
            renderCameraInfo(&camera);

            /* ++p->x; */
            /* p->y = pow(2.0, p->x); */
            for (int i = 0; i < objects->length; ++i) {
                Object3D* o = (Object3D*)RingBuffer_get(objects, i);
                Object3D_timeStep(o);
                if (o->needsUpdate) {
                    renderObject(o);
                    o->needsUpdate = false;
                }
                drawPoints(o->points);
                drawLines(o->lines);
            }
            
            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
