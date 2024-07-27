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
LL *lines;

void just_testing() {
    Point point = {.x = 420, .y = 69, .z = 0};
    LL_push(points, &point, sizeof(Point));

    Point p2 = {.x = 3, .y = 32, .z = 0};
    LL_push(points, &p2, sizeof(Point));

    Line line1 = {.start = &point, .end = &p2};
    LL_push(lines, &line1, sizeof(Line));
}

void drawPoints() {
    for (int i = 0; i < points->len; ++i) {
        // TODO: optimize traversing
        Point curr_point = *(Point*)LL_get(points, i)->val;
        DrawPoint3D(curr_point, RED);
    }
}

void drawLines() {
    Node *curr_node = lines->head;
    for (int i = 0; i < lines->len; ++i) {
        Line curr_line = *(Line*)LL_get(lines, i)->val;
        DrawLine(curr_line.start->x, curr_line.start->y, curr_line.end->x, curr_line.end->y, RED);
        curr_node = curr_node->next;
    }
}

void draw() {
    drawLines();
}

int main() {
    points = LL_new();
    lines = LL_new();

    just_testing();

    srand(time(NULL));

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "Gierka");

    while (!WindowShouldClose()) {
        BeginDrawing();

            ClearBackground(RAYWHITE);

            point.y += 1;
            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
