#ifndef THREEDENGINETYPEDEFS_H
#define THREEDENGINETYPEDEFS_H

#include <raylib.h>
#include <stdint.h>
#include <stdlib.h>
#include "ringbuf.h"

typedef struct point {
    double x;
    double y;
    double z;
    double w;
} Point;

Point *Point_new(double x, double y, double z) {
    Point *p = malloc(sizeof(Point));
    p->x = x;
    p->y = y;
    p->z = z;
    p->w = 1;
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

typedef struct object3d {
    RingBuffer *points;
    RingBuffer *lines;
} Object3D;

Object3D *Object3D_new(RingBuffer *points, RingBuffer *lines) {
    Object3D *o = malloc(sizeof(Object3D));
    o->points = points;
    o->lines = lines;
    return o;
}

#endif
