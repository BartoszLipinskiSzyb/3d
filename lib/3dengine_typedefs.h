#include <raylib.h>
#include <stdint.h>

typedef Vector3 Point;

typedef struct line {
    Point *start;
    Point *end;
} Line;
