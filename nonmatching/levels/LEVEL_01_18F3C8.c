/*
 * USA LEVEL_01.REL:0x18F3C8, pinned -O2 -G0.
 * 392/388 linked bytes, 97 differing words,
 * first difference at +0x4.
 * Reopen when evidence can recover the stack layout and lifetime of the
 * separate XZ vectors.
 */

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int header;
    Vec4 *point;
} PointList;

typedef struct {
    Vec2 position;
    char pad08[0x10];
    PointList *start;
    PointList *end;
} Path;

typedef struct {
    char pad00[0x10];
    Vec2 direction;
} Segment;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x14];
    Path *path;
    Segment *segments;
} Object;

extern float func_1129B8(Vec2 *start, Vec2 *direction, Vec2 *position, Vec2 *offset);
extern void func_18F158(Object *object, float *point, float scale);

void func_18F3C8(Object *object, unsigned char index, float scale)
{
    Path *path = object->path;
    Vec4 *start = &path->start->point[index];
    Vec4 *end;
    Vec2 start_xz;
    Vec2 position;
    Vec2 offset;
    float point[3];
    float t;
    float from_start;
    float minimum = 0.0f;
    float maximum = 1.0f;
    const float *clamped;

    start_xz.x = start->x;
    position.x = object->position.x;
    position.z = object->position.z;
    start_xz.z = start->z;
    offset.x = path->position.x - position.x;
    offset.z = path->position.z - position.z;
    t = func_1129B8(&start_xz, &object->segments[index].direction,
                    &position, &offset);
    if (t < minimum)
        clamped = &minimum;
    else if (maximum < t)
        clamped = &maximum;
    else
        clamped = &t;
    t = *clamped;

    from_start = 1.0f - t;
    end = &path->end->point[index];
    point[0] = from_start * start->x;
    point[1] = from_start * start->y;
    point[2] = from_start * start->z;
    point[0] += end->x * t;
    point[1] += end->y * t;
    point[2] += end->z * t;
    func_18F158(object, point, scale);
}
