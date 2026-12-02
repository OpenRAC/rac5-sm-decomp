/*
 * USA LEVEL_02.REL 0x088640. pinned GCC, GNU EE assembler, SN linker, -quiet -O2
 * -G0.
 * 844 of 844 bytes, 206 differing words, first changed byte +0x0.
 * 3D model bounds. Reads the entry selector and shape layouts, uses the accepted
 * LEVEL_02 helper roles at 087650 and 087710 plus the shared min/max operation.
 * The other bounds body has a distinct planar/grounded role.
 * Check the original per-shape bounds layout and recover the three-dimensional
 * accumulator lifetimes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int type;
    Vec3 vector;
    char tail[0x28 - 0x10];
} Shape;

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x34];
    Vec3 lo;
    Vec3 hi;
} ExtraExtent;

typedef struct {
    char pad00[0x0c];
    ShapeList *first;
    ShapeList *second;
    ExtraExtent *extra;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
} ModelTable;

typedef struct {
    Vec3 scale;
    char pad0c[0x40 - 0x0c];
    ModelTable *model;
    unsigned char entry;
} Model;

extern void func_087710(Vec3 *, Vec3 *, Shape *);
extern void func_087650(float *, float *, const float *, const float *);
extern void func_121308(void *, void *, void *, void *, Vec3 *, Vec3 *);
extern float sqrtf(float);

static __inline__ void accumulate(Vec3 *lo, Vec3 *hi, ShapeList *list)
{
    Shape *first = list->shapes;
    Shape *end = first + list->count;
    Vec3 next_lo, next_hi;

    if (first != end) {
        func_087710(lo, hi, first++);
        while (first != end) {
            func_087710(&next_lo, &next_hi, first++);
            func_121308(lo, hi, lo, hi, &next_lo, &next_hi);
        }
    }
}

int func_088640(Vec3 *lo, Vec3 *hi, Model *object)
{
    ModelEntry *entry;
    ShapeList *first, *second;
    ExtraExtent *extra;
    Vec3 local_lo[4], local_hi[4];
    Vec3 center, half;
    unsigned int count = 0, i;
    float scale;

    if (object->model == 0)
        return 0;
    entry = (ModelEntry *)((unsigned int)object->model->entries +
                          object->entry * sizeof(ModelEntry));
    if (entry == 0)
        return 0;
    first = entry->first;
    extra = entry->extra;
    second = entry->second;

    if (first != 0 && first->count != 0) {
        accumulate(local_lo, local_hi, first);
        count = 1;
    }
    if (second != 0 && second->count != 0) {
        accumulate(local_lo + count, local_hi + count, second);
        count++;
    }
    if (extra != 0) {
        center.x = (extra->lo.x + extra->hi.x) * 0.5f;
        center.y = (extra->lo.y + extra->hi.y) * 0.5f;
        center.z = (extra->lo.z + extra->hi.z) * 0.5f;
        half.x = center.x - extra->lo.x;
        half.y = center.y - extra->lo.y;
        half.z = center.z - extra->lo.z;
        func_087650(&local_lo[count].x, &local_hi[count].x, &center.x, &half.x);
        count++;
    }
    if (count == 0)
        return 0;

    *lo = local_lo[0];
    *hi = local_hi[0];
    for (i = 1; i != count; i++)
        func_121308(lo, hi, lo, hi, local_lo + i, local_hi + i);

    scale = sqrtf(object->scale.x * object->scale.x +
                  object->scale.y * object->scale.y +
                  object->scale.z * object->scale.z);
    lo->x *= scale;
    lo->y *= scale;
    lo->z *= scale;
    hi->x *= scale;
    hi->y *= scale;
    hi->z *= scale;
    return 1;
}
