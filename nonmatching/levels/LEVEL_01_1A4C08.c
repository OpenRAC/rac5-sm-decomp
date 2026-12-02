/*
 * USA LEVEL_01.REL:0x1A4C08, pinned -O2 -G0.
 * 312/320 linked bytes, 72 differing words,
 * first difference at +0x10.
 * Reopen when evidence can compare the scoped hit record to the related
 * layouts and recover the fallback block shape.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Object;

typedef struct {
    char pad00[0x10];
    Object *object;
    int kind;
    Vec3 point;
    float distance;
} Hit;

extern int func_021F00(float *distance, Hit *hit, Vec3 *origin,
                       const Vec3 *direction, unsigned int mask,
                       void *context, int mode, float limit);

int func_1A4C08(Object *object, Hit *hit, const Vec3 *direction,
                const Object *ignored, float limit)
{
    Vec3 origin;
    float distance;

    hit->kind = 0;
    origin.x = object->position.x;
    origin.y = object->position.y;
    origin.z = object->position.z;
    if ((unsigned char)func_021F00(&hit->distance, hit, &origin,
                                   direction, 0x28, 0, 0, limit) != 0 &&
        (hit->kind != 2 || (hit->object != object && hit->object != ignored))) {
        distance = hit->distance;
        hit->point.x = origin.x + direction->x * distance;
        hit->point.y = origin.y + direction->y * distance;
        hit->point.z = origin.z + direction->z * distance;
        return 1;
    }

    object->position.x = origin.x + direction->x * limit;
    object->position.y = origin.y + direction->y * limit;
    object->position.z = origin.z + direction->z * limit;
    return 0;
}
