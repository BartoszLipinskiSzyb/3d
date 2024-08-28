#ifndef THREEDENGINETYPEDEFS_H
#define THREEDENGINETYPEDEFS_H

#include <raylib.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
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
    l->start = malloc(sizeof(Point));
    memcpy(l->start, start, sizeof(Point));
    l->end = malloc(sizeof(Point));
    memcpy(l->end, end, sizeof(Point));
    return l;
}

typedef struct object3d {
    char *id;
    RingBuffer *points;
    RingBuffer *lines;
} Object3D;

Object3D *Object3D_new(RingBuffer *points, RingBuffer *lines, const char *id) {
    Object3D *o = malloc(sizeof(Object3D));
    o->points = malloc(sizeof(RingBuffer));
    memcpy(o->points, points, sizeof(RingBuffer));
    o->lines = malloc(sizeof(RingBuffer));
    memcpy(o->lines, lines, sizeof(RingBuffer));
    o->id = malloc(strlen(id) + 1);
    memcpy(o->id, id, strlen(id) + 1);
    return o;
}

#endif
