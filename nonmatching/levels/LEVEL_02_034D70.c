/* Retained reconstruction for LEVEL_02.REL [0x034D70, 0x035090).
 *
 * The pinned SN link emitted 792 of 800 bytes. 172 words differ. First difference +0x8.
 *
 * Takes a cursor and a 3D target. A local projection helper returns f0. Both directions
 * update remaining displacement only after endpoint clamps.
 *
 * Use the matched neighboring path code to recover exact loop counter and wrap types. The
 * repeated projection helper needs a per-placement binding.
 */

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad00[4];
    Vec4 *points;
    unsigned char pad08[0x0c];
    unsigned char count;
} Path;

typedef struct {
    unsigned char pad00[0x10];
    Vec2 delta;
} Edge;

typedef struct {
    Vec2 current;
    Vec2 start;
    unsigned char pad10[8];
    Path *path;
    Path *opposite;
    unsigned char pad20[8];
    Edge *edges;
    unsigned char stop;
    unsigned char start_index;
} Cursor;

extern float func_118D00(Vec2 *, Vec2 *, Vec2 *, Vec2 *);

#define USE_EDGE(point_index) \
    do { \
        Vec4 *point = &points[point_index]; \
        Vec2 *edge = &cursor->edges[point_index].delta; \
        Vec2 start; \
        float fraction; \
        \
        start.x = point->x; \
        start.z = point->z; \
        fraction = func_118D00(&start, edge, &cursor->current, &remaining); \
        if (fraction > 1.0f) { \
            cursor->current.x = opposite[point_index].x; \
            cursor->current.z = opposite[point_index].z; \
            remaining.x = target->x - cursor->current.x; \
            remaining.z = target->z - cursor->current.z; \
        } else if (fraction < 0.0f) { \
            cursor->current.x = point->x; \
            cursor->current.z = point->z; \
            remaining.x = target->x - cursor->current.x; \
            remaining.z = target->z - cursor->current.z; \
        } else { \
            cursor->current.x = point->x + edge->x * fraction; \
            cursor->current.z = point->z + edge->z * fraction; \
        } \
    } while (0)

void func_034D70(Cursor *cursor, const Vec4 *target)
{
    Vec4 *points = cursor->path->points;
    Vec4 *opposite = cursor->opposite->points;
    unsigned int stop = cursor->stop;
    short index = cursor->start_index;
    unsigned char last = cursor->path->count - 1;
    Vec2 remaining;

    cursor->current.x = cursor->start.x;
    cursor->current.z = cursor->start.z;
    remaining.x = target->x - cursor->current.x;
    remaining.z = target->z - cursor->current.z;

    if (remaining.x * remaining.x + remaining.z * remaining.z == 0.0f)
        return;

    if (stop < (unsigned int)index) {
        while (index != stop) {
            unsigned char current = ++index;
            if (index >= last)
                current = 0;
            USE_EDGE(current);
            if (index >= last - 1)
                index = 0;
        }
    } else {
        while (index != stop) {
            USE_EDGE(index);
            --index;
            if (index < 0)
                index = last - 1;
        }
    }
}
