/* LEVEL_15/21:0x128320 emits visible instance records from linked batches. */

/* USA LEVEL_15 and LEVEL_21, pinned.
 * 640 of 636 linked bytes in length, 143 differing words.
 * First differing word at body offset 0x4.
 * Reopen when further source evidence is available. Review the culling-mask return contract and recover the register lifetimes across per-instance scaling.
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
    char pad00[4];
    float size;
    char pad08[0x18];
    Transform transform;
    char pad50[0x54];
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
    Vec3 origin;
    float radius;
    float scale;
    char pad4C[0x80];
    int drawFlags[2];
} Object;

extern RenderPool D_0017B278;
extern int *D_0015B710;

extern float sqrtf(float);
extern void func_0ECD00(Transform *, int, Transform *, float, float, float);
extern void func_0EABF0(Vec3 *, Transform *, Vec3 *);
extern int func_060200(Vec3 *, float);
extern void func_029CF8(RenderEntry *, void *, void *, void *, int, int, float);
extern void func_02AC00(int, int, int, char *, int *, int, int);

void func_128320(Object *object)
{
    RenderPool *pool = &D_0017B278;
    RenderEntry *first = pool->next;
    int capacity = pool->limit - first;
    RenderEntry *dst = first;
    RenderEntry *end = first + capacity;
    int context = *D_0015B710;
    char *model = object->model;
    Vec3 base;
    float reciprocal = 1.0f / object->scale;
    float size = object->scale;
    float radius = object->radius;
    int *flags = object->drawFlags;
    Batch *batch;
    int count;

    base.x = reciprocal * object->origin.x;
    base.y = reciprocal * object->origin.y;
    base.z = reciprocal * object->origin.z;
    if (first >= end)
        return;
    for (batch = object->batches; batch; batch = batch->next) {
        Instance *entry = batch->instances;
        Instance *last = entry + batch->count;

        for (; entry != last; ++entry) {
            Transform scaled;
            Vec3 point;
            float scale = entry->size * size;
            float bound = entry->size * radius;
            int mask;

            func_0ECD00(&scaled, 0, &entry->transform, scale, scale, scale);
            func_0EABF0(&point, &scaled, &base);
            mask = func_060200(&point, bound);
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
