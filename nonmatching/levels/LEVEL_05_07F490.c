/* LEVEL_05.REL 0x07F490, 844-byte body.
 * Accumulates three-dimensional bounds from up to two shape lists and a bounds record.
 * The pinned route links 896 of 844 bytes, with 219 differing words from +0x4.
 * Recover the low and high vector scratch lifetimes, the in-place bounds merge, and the original inline square-root schedule.
 */
typedef struct {
    float component[3];
} Vec3;

typedef struct {
    int type;
    Vec3 center;
    char pad10[4];
    float extent[2];
    char pad1c[0x0c];
} Shape;

typedef struct {
    unsigned char count;
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x34];
    Vec3 lower;
    Vec3 upper;
} Bounds;

typedef struct {
    char pad00[0x0c];
    ShapeList *first;
    ShapeList *second;
    Bounds *bounds;
    char pad18[0x1c];
} PoseEntry;

typedef struct {
    char pad00[4];
    PoseEntry *entries;
} PoseTable;

typedef struct {
    Vec3 basis;
    char pad0c[0x34];
    PoseTable *table;
    unsigned char selected;
} PoseObject;

extern void func_07E560(Vec3 *, Vec3 *, Shape *);
extern void func_116ED8(Vec3 *, Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern void func_07E4A0(float *, float *, const float *, const float *);
extern float sqrtf(float);

int func_07F490(Vec3 *out_low, Vec3 *out_high, PoseObject *object)
{
    Vec3 low[4];
    Vec3 high[4];
    Vec3 center;
    Vec3 half;
    PoseEntry *entry;
    ShapeList *second;
    Bounds *bounds;
    unsigned int count = 0;
    unsigned int i;
    float scale;

    if (object->table == 0)
        return 0;
    entry = object->table->entries + object->selected;
    if (entry == 0)
        return 0;

    second = entry->second;
    bounds = entry->bounds;
    if (entry->first != 0 && entry->first->count != 0) {
        Shape *current = entry->first->shapes;
        Shape *end = current + entry->first->count;

        if (current != end) {
            func_07E560(&low[0], &high[0], current++);
            while (current != end) {
                func_07E560(&center, &half, current++);
                func_116ED8(&low[0], &high[0], &low[0], &high[0], &center, &half);
            }
        }
        count = 1;
    }

    if (second != 0 && second->count != 0) {
        Shape *current = second->shapes;
        Shape *end = current + second->count;
        Vec3 *lo = &low[count];
        Vec3 *hi = &high[count];
        count++;
        if (current != end) {
            func_07E560(lo, hi, current++);
            while (current != end) {
                func_07E560(&center, &half, current++);
                func_116ED8(lo, hi, lo, hi, &center, &half);
            }
        }
    }

    if (bounds != 0) {
        center.component[0] = (bounds->lower.component[0] + bounds->upper.component[0]) * 0.5f;
        center.component[1] = (bounds->lower.component[1] + bounds->upper.component[1]) * 0.5f;
        center.component[2] = (bounds->lower.component[2] + bounds->upper.component[2]) * 0.5f;
        half.component[0] = center.component[0] - bounds->lower.component[0];
        half.component[1] = center.component[1] - bounds->lower.component[1];
        half.component[2] = center.component[2] - bounds->lower.component[2];
        func_07E4A0(low[count].component, high[count].component, center.component, half.component);
        count++;
    }

    if (count == 0)
        return 0;

    out_low->component[0] = low[0].component[0];
    out_low->component[1] = low[0].component[1];
    out_low->component[2] = low[0].component[2];
    out_high->component[0] = high[0].component[0];
    out_high->component[1] = high[0].component[1];
    out_high->component[2] = high[0].component[2];
    for (i = 1; i != count; i++)
        func_116ED8(out_low, out_high, out_low, out_high, &low[i], &high[i]);

    scale = sqrtf(object->basis.component[0] * object->basis.component[0] +
                  object->basis.component[1] * object->basis.component[1] +
                  object->basis.component[2] * object->basis.component[2]);
    out_low->component[0] *= scale;
    out_low->component[1] *= scale;
    out_low->component[2] *= scale;
    out_high->component[0] *= scale;
    out_high->component[1] *= scale;
    out_high->component[2] *= scale;
    return 1;
}
