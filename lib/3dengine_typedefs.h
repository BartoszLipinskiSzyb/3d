#ifndef THREEDENGINETYPEDEFS_H
#define THREEDENGINETYPEDEFS_H

#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ringbuf.h"

typedef struct point {
    double x;
    double y;
    double z;
    double w;
    double screenX;
    double screenY;
} Point;

Point *Point_new(double x, double y, double z) {
    Point *p = malloc(sizeof(Point));
    p->x = x;
    p->y = y;
    p->z = z;
    p->w = 1.0f;
    p->screenX = -1.0f;
    p->screenY = -1.0f;
    return p;
}

Point *Point_new_fromVector(Vector3 v) {
    Point *p = malloc(sizeof(Point));
    p->x = v.x;
    p->y = v.y;
    p->z = v.z;
    p->w = 1.0f;
    p->screenX = -1.0f;
    p->screenY = -1.0f;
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

typedef struct index2 {
    int x;
    int y;
} Index2;

Line *Line_newIdx(RingBuffer *points, Index2 i) {
    Line *l = Line_new((Point*)RingBuffer_get(points, i.x), (Point*)RingBuffer_get(points, i.y));
    return l;
}


typedef struct object3d {
    char *id;
    RingBuffer *points;
    RingBuffer *lines;
    Transform transform;
    Vector3 speed;
    Vector3 angularSpeed;
    float mass;
    bool needsUpdate;
} Object3D;

Object3D *Object3D_new(RingBuffer *points, RingBuffer *lines, const char *id) {
    Object3D *o = malloc(sizeof(Object3D));

    o->points = malloc(sizeof(RingBuffer));
    memcpy(o->points, points, sizeof(RingBuffer));

    o->lines = malloc(sizeof(RingBuffer));
    memcpy(o->lines, lines, sizeof(RingBuffer));
    for (int i = 0; i < lines->length; ++i) {
        Line *tempLine = (Line*)RingBuffer_get(lines, i);
        RingBuffer_set(o->lines, i, (void*)Line_new(tempLine->start, tempLine->end));
    }

    o->transform.translation = (Vector3){0};
    o->transform.rotation = (Quaternion){0};
    o->speed = (Vector3){0};
    o->angularSpeed = (Vector3){0};

    o->needsUpdate = true;

    o->id = malloc(strlen(id) + 1);
    memcpy(o->id, id, strlen(id) + 1);

    memset(points, 0, sizeof(RingBuffer));
    free(points);
    memset(lines, 0, sizeof(RingBuffer));
    free(lines);

    return o;
}

Object3D *Object3D_newDirect(Point *points, int pointsCount, Line *lines, int linesCount, const char *id) {
    Object3D *o = malloc(sizeof(Object3D));

    o->lines = RingBuffer_new(1, sizeof(Line));

    return NULL;
}

Object3D *Object3D_getById(RingBuffer *rb, const char* id) {
    for (int i = 0; i < rb->length; ++i) {
        Object3D *currObj = (Object3D*)RingBuffer_get(rb, i);
        if (strcmp(id, currObj->id) == 0) {
            return currObj;
        }
    }
    printf("Warning: Object with id %s not found!\n", id);
    exit(-1);
    return NULL;
}

void Object3D_shift(Object3D *o, Vector3 *v) {
    o->transform.translation.x += v->x;
    o->transform.translation.y += v->y;
    o->transform.translation.z += v->z;
    o->needsUpdate = true;
}

void Object3D_setPosition(Object3D *o, Vector3 pos) {
    o->transform.translation = pos;
    o->needsUpdate = true;
}

void Object3D_rotate(Object3D *o, Vector3 *v) {
    o->transform.rotation.x += v->x;
    o->transform.rotation.y += v->y;
    o->transform.rotation.z += v->z;
    o->needsUpdate = true;
}

void Object3D_setRotation(Object3D *o, Vector3 rot) {
    o->transform.rotation = (Quaternion){rot.x, rot.y, rot.z, 0.0f};
    o->needsUpdate = true;
}

void Object3D_setSpeed(Object3D *o, Vector3 speed) {
    o->speed = speed;
}

void Object3D_setAngularSpeed(Object3D *o, Vector3 angularSpeed) {
    o->angularSpeed = angularSpeed;
}

void Object3D_timeStep(Object3D *o) {
    Object3D_rotate(o, &(o->angularSpeed));
    Object3D_shift(o, &(o->speed));
}

typedef struct cameraProp {
    float f;
    float n;
    float fov;
} CameraProp;

#endif
