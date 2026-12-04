/* USA LEVEL_01.REL:0x082110, 844-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0.
 * 860 of 844 bytes compiled. First differing word +0x0. The sqrtf call is
 * shifted by 24 bytes.
 * Reopen: Recover the two list lifetimes and preserve the distinct planar
 * extent helpers and vector copy schedule.
 */
typedef struct {
    float x, y, z;
} Point;

typedef struct Shape {
    char data[0x28];
} Shape;

typedef struct {
    unsigned char count;
    Shape *items;
} ShapeList;

typedef struct {
    char pad00[0x34];
    Point first;
    Point second;
} Box;

typedef struct {
    char pad00[0x0c];
    ShapeList *first;
    ShapeList *second;
    Box *box;
    char pad18[0x1c];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
} Model;

typedef struct {
    Point scale;
    char pad0c[0x34];
    Model *model;
    unsigned char entry;
} ShapeObject;

extern void func_0810B0(Point *lo, Point *hi, Shape *shape);
extern void func_080FE0(float *lo, float *hi, float *center, float *half);
extern void func_11AFC0(Point *lo, Point *hi, const Point *lo_a,
                        const Point *hi_a, const Point *lo_b, const Point *hi_b);
extern float sqrtf(float squared);

static __inline__ void collect(Point *lo, Point *hi, ShapeList *list)
{
    Shape *item = list->items;
    Shape *end = item + list->count;
    Point other_lo, other_hi;

    if (item == end)
        return;
    func_0810B0(lo, hi, item++);
    while (item != end) {
        func_0810B0(&other_lo, &other_hi, item++);
        func_11AFC0(lo, hi, lo, hi, &other_lo, &other_hi);
    }
}

int func_082110(Point *lo, Point *hi, ShapeObject *object)
{
    Point lows[4], highs[4];
    ModelEntry *entry;
    unsigned int count = 0;
    unsigned int i;
    unsigned int entry_address;
    float scale;

    if (!object->model)
        return 0;
    entry_address = (unsigned int)object->model->entries + object->entry * sizeof(*entry);
    if (!entry_address)
        return 0;
    entry = (ModelEntry *)entry_address;
    if (entry->first && entry->first->count) {
        collect(&lows[count], &highs[count], entry->first);
        ++count;
    }
    if (entry->second && entry->second->count) {
        collect(&lows[count], &highs[count], entry->second);
        ++count;
    }
    if (entry->box) {
        Box *box = entry->box;
        float center[3], half[3];

        center[0] = (box->first.x + box->second.x) * 0.5f;
        center[1] = (box->first.y + box->second.y) * 0.5f;
        center[2] = (box->first.z + box->second.z) * 0.5f;
        half[0] = center[0] - box->first.x;
        half[1] = center[1] - box->first.y;
        half[2] = center[2] - box->first.z;
        func_080FE0((float *)&lows[count], (float *)&highs[count], center, half);
        ++count;
    }
    if (!count)
        return 0;

    *lo = lows[0];
    *hi = highs[0];
    for (i = 1; i < count; ++i)
        func_11AFC0(lo, hi, lo, hi, &lows[i], &highs[i]);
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
