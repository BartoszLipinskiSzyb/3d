#include <raylib.h>
#include <stdint.h>
#include <stdlib.h>

typedef Vector3 Point;

Point *Point_new(double x, double y, double z) {
    Point *p = malloc(sizeof(Point));
    p->x = x;
    p->y = y;
    p->z = z;
    return p;
}

typedef struct line {
    Point *start;
    Point *end;
} Line;

Line *Line_new(Point *start, Point *end) {
    Line *l = malloc(sizeof(Line));
    l->start = start;
    l->end = end;
    return l;
}
