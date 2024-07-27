#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "../lib/linked_list.h"
#include "../lib/3dengine_typedefs.h"

static const int window_width = 800;
static const int window_height = 600;

LL *points;

void just_testing() {
}

void drawPoints() {
    printf("List of points to draw:\n");
    LL_print(points);

    for (int i = 0; i < points->len; ++i) {
        // TODO: optimize traversing
        Point curr_point = *(Point*)LL_get(points, i)->val;
        DrawPoint3D(curr_point, RED);
    }
}

void draw() {
    drawPoints();
}

int main() {
    points = LL_new();

    Point point = {.x = 420, .y = 69, .z = 0};
    LL_push(points, &point, sizeof(Point));

    srand(time(NULL));

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "Gierka");

    while (!WindowShouldClose()) {
        BeginDrawing();

            ClearBackground(RAYWHITE);

            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
