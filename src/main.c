#include <math.h>
#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "../lib/linked_list.h"
#include "../lib/3dengine_typedefs.h"
#include "../lib/ringbuf.h"

static const int window_width = 800;
static const int window_height = 600;

RingBuffer *points;
RingBuffer *lines;

Line *Line_newIdx(RingBuffer *points, int startIdx, int endIdx) {
    Line *l = Line_new((Point*)RingBuffer_get(points, startIdx), (Point*)RingBuffer_get(points, endIdx));
    return l;
}

void drawPoints() {
    for (int i = 0; i < points->length; ++i) {
        // TODO: optimize traversing
        Point p = *(Point*)RingBuffer_get(points, i);
        /* printf("Point at: %f %f\n", p.x, p.y); */
        //DrawPoint3D(*(Point*)RingBuffer_get(points, i), RED);
        DrawLine(p.x, p.y, p.x + 1, p.y + 1, BLUE);
    }
}

void drawLines() {
    Node *curr_node = RingBuffer_get(lines, 0);
    for (int i = 0; i < lines->length; ++i) {
        Line *curr_line  = (Line*)RingBuffer_get(lines, i);
        DrawLine(curr_line->start->x, curr_line->start->y, curr_line->end->x, curr_line->end->y, RED);
        curr_node = curr_node->next;
    }
}

void draw() {
    drawPoints();
    drawLines();
}

void testing(){
    RingBuffer *rb = RingBuffer_new(8, sizeof(uint32_t));
    int a = 0x42;
    RingBuffer_push(rb, &a);
    int b = 0x69;
    RingBuffer_push(rb, &b);
    RingBuffer_print(rb);

    printf("\nFINISHED TESTING\n");
}

#define CUBE_POINTS_AMOUNT 8
#define CUBE_LINES_AMOUNT 12
int main() {
    Point *cubePoints[] = {
        Point_new(0, 0, 0),
        Point_new(0, 0, 1),
        Point_new(0, 1, 0),
        Point_new(0, 1, 1),
        Point_new(1, 0, 0),
        Point_new(1, 0, 1),
        Point_new(1, 1, 0),
        Point_new(1, 1, 1),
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
    lines = RingBuffer_appendArr(lines, (void*)cubeLines, 1);

    srand(time(NULL));

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "Gierka");

    while (!WindowShouldClose()) {
        BeginDrawing();

            ClearBackground(RAYWHITE);
                
            Point *p = (Point*)RingBuffer_get(points, 0);
            ++p->x;
            /* p->y = pow(2.0, p->x); */
            p->y = sqrt(9.0);

            draw();

        EndDrawing();
    }

    CloseWindow();

    printf("\n\nEXITING NOW!\n\n\n");
    return 0;
}
