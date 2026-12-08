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
RingBuffer *lines;
RingBuffer *objects;

double perspectiveMatrix[4][4] = Matrix_IDENTITY;

int SCREEN_OFFSET_X = 300;
int SCREEN_OFFSET_Y = 300;

#define CROSSHAIR_LENGTH 20
#define MOVEMENT_SPEED 5.0f
#define ROTATION_SPEED 0.05f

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

    // AutomationEventList aeList = LoadAutomationEventList(0);
    // SetAutomationEventList(&aeList);
    // StartAutomationEventRecording();

    CameraProp camera = {.f = 20.0f, .n = 0.1f, .fov = PI};
    setProjectionMatrix(&camera);

    Object3D_setPosition(ob, (Vector3){.x = 0, .y = 0, .z = -130});
    Object3D_setRotation(ob, (Vector3){.x = 0, .y = 0, .z = 0});

    keyBindings = RingBuffer_new(8, sizeof(KeyBinding));

    KeyBinding rotX = {.keyUp = KEY_UP, .keyDown = KEY_DOWN, .value = &(ob->angularSpeed.x), .increment = ROTATION_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f};
    RingBuffer_push(keyBindings, &rotX);
    KeyBinding rotY = {.keyUp = KEY_RIGHT, .keyDown = KEY_LEFT, .value = &(ob->angularSpeed.y), .increment = ROTATION_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f};
    RingBuffer_push(keyBindings, &rotY);
    KeyBinding rotZ = {.keyUp = KEY_PAGE_DOWN, .keyDown = KEY_PAGE_UP, .value = &(ob->angularSpeed.z), .increment = ROTATION_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f};
    RingBuffer_push(keyBindings, &rotZ);

    KeyBinding speedX = {.keyUp = KEY_J, .keyDown = KEY_K, .value = &(ob->speed.x), .increment = MOVEMENT_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f};
    RingBuffer_push(keyBindings, &speedX);
    KeyBinding speedY = {.keyUp = KEY_L, .keyDown = KEY_H, .value = &(ob->speed.y), .increment = MOVEMENT_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f};
    RingBuffer_push(keyBindings, &speedY);
    KeyBinding speedZ = {.keyUp = KEY_N, .keyDown = KEY_M, .value = &(ob->speed.z), .increment = MOVEMENT_SPEED, .type = KEYBINDING_SET, .defaultValue = 0.0f};
    RingBuffer_push(keyBindings, &speedZ);

    KeyBinding zero = {.keyUp = KEY_ZERO, .value = test, .type = KEYBINDING_EXECUTE};
    RingBuffer_push(keyBindings, &zero);

    KeyBinding changeFov = {.keyUp = KEY_Q, .keyDown = KEY_A, .value = &(camera.fov), .increment = 0.1f, .type = KEYBINDING_INCREMENT};
    RingBuffer_push(keyBindings, &changeFov);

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
