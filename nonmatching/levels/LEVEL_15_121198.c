/* LEVEL_15/21:0x121198 emits visible instance records from linked batches. */

/* USA LEVEL_15 and LEVEL_21, pinned.
 * 568 of 568 linked bytes in length, 98 differing words.
 * First differing word at body offset 0x8.
 * Reopen when further source evidence is available. Recover the render pool and batch cursor lifetime in the closely related complete bodies.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axes[3], position;
} Transform;

typedef struct {
    Vec3 point;
    float radius;
} Sample;

typedef struct {
    Transform transform;
    char pad30[0x58];
} Instance;

typedef struct Batch Batch;
struct Batch {
    Batch *next;
    char pad04[8];
    Instance *instances;
    int count;
};

typedef struct {
    char entry[0x90];
} RenderEntry;

typedef struct {
    char pad00[0x1A9C];
    RenderEntry *next, *limit;
} RenderPool;

typedef struct {
    char pad00[0xC];
    float radius, factor;
} Shape;

typedef struct {
    char pad00[8];
    Batch *batches;
    char pad0C[0x10];
    char *model;
    int drawFlags[2];
    char pad28[0x10];
    Shape *shape;
    char pad3C[4];
    float scale;
} Object;

extern RenderPool D_0017B278;
extern int *D_0015B710;

extern float sqrtf(float);
extern void func_0ECD00(Transform *, int, Transform *, float, float, float);
extern void func_0EABF0(Vec3 *, Transform *, Vec3 *);
extern int func_060238(Sample *);
extern void func_029CF8(RenderEntry *, void *, void *, void *, int, int, float);
extern void func_02AC00(int, int, int, char *, int *, int, int);

void func_121198(Object *object)
{
    RenderPool *pool = &D_0017B278;
    RenderEntry *first = pool->next;
    int capacity = pool->limit - first;
    RenderEntry *dst = first;
    RenderEntry *end = first + capacity;
    int context = *D_0015B710;
    char *model = object->model;
    int *flags = object->drawFlags;
    float *params = (float *)((char *)model + 4);
    float size = object->scale;
    Sample sample;
    Batch *batch;
    int count;

    sample.radius = object->shape->radius * object->shape->factor;
    if (first >= end)
        return;
    for (batch = object->batches; batch; batch = batch->next) {
        Instance *entry = batch->instances;
        Instance *last = entry + batch->count;

        for (; entry != last; ++entry) {
            Transform scaled;
            int mask;

            func_0ECD00(&scaled, 0, &entry->transform, size, size, size);
            func_0EABF0(&sample.point, &scaled, (Vec3 *)params);
            mask = func_060238(&sample);
            if (mask != 0) {
                Vec3 *axis = &scaled.axes[2];
                float inv = 1.0f / sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
                func_029CF8(dst, model, &scaled, &scaled.position, context, mask, inv);
                if (++dst == end)
                    break;
            }
        }
    }
    count = dst - first;
    pool->next += count;
    if (count > 0)
        func_02AC00(0, (int)first, count, model, flags, 0, 0);
}
