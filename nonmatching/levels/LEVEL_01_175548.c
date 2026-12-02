/* USA LEVEL_01.REL:0x175548, measured with the pinned compiler.
 * 676 of 740 bytes, 181 differing words, first at +0x00.
 * Recover the retail pool guard and the frustum sample lifetimes.
 */
typedef struct RenderRecord {
    unsigned int words[0x90 / 4];
} RenderRecord;

typedef struct RenderPool {
    char pad_00[0x1A9C];
    RenderRecord *cursor;
    RenderRecord *end;
} RenderPool;

typedef struct RenderContext {
    int count;
    int mask;
    int filter;
    char pad_0C[0xA];
    unsigned char mode;
} RenderContext;

typedef struct Transform {
    float basis[3][3];
    float position[3];
} Transform;

typedef struct Sample {
    float x, y, z, radius;
} Sample;

typedef struct ObjectBounds {
    char pad_00[4];
    float bias;
    char pad_08[8];
    float extent1;
    float extent2;
} ObjectBounds;

typedef struct ObjectCache {
    unsigned int stamp;
    int visible;
} ObjectCache;

typedef struct Obj {
    char pad_00[0x20];
    float direction[3];
    char pad_2C[4];
    float position[3];
    char pad_3C[0x18];
    ObjectBounds *bounds;
    ObjectCache *cache;
} Obj;

typedef struct Entry {
    Obj *obj;
    char pad_04[0x18];
} Entry;

typedef struct Group {
    struct Group *next;
    char pad_04[8];
    Entry *entries;
    unsigned int count;
} Group;

typedef struct Model {
    char pad_00[0x10];
    float scale;
    char pad_14[0x20];
    int flags;
} Model;

typedef struct Request {
    char pad_00[8];
    Group *groups;
    char pad_0C[0x10];
    Model model;
} Request;

extern RenderPool D_002330F8;
extern unsigned int D_001F3FB8;

extern void func_034098(RenderContext *, int, int, int);
extern int func_07B3A8(Sample *);
extern float func_175A68(Entry *, Transform *);
extern int func_07B460(Sample *);
extern void func_034880(RenderRecord *, Model *, Transform *, float *, int, int, float);
extern void func_035788(int, RenderRecord *, int, Model *, RenderContext *, int, int);
extern float sqrtf(float);

void func_175548(Request *request)
{
    RenderRecord *begin = D_002330F8.cursor;
    RenderRecord *cursor = begin;
    RenderRecord *end = begin + (D_002330F8.end - begin);
    Model *model = &request->model;
    RenderContext context;
    Group *group;
    int count;

    if (begin >= end)
        return;

    func_034098(&context, -1, -1, 1);
    for (group = request->groups; group != 0; group = group->next) {
        Entry *entry;
        Entry *last = group->entries + group->count;

        for (entry = group->entries; entry != last; ++entry) {
            Obj *obj = entry->obj;
            ObjectCache *cache = obj->cache;
            Sample sample;
            Transform transform;
            int visibility;

            if (cache->stamp != D_001F3FB8) {
                ObjectBounds *bounds = obj->bounds;
                float extent;

                cache->stamp = D_001F3FB8;
                sample.x = obj->position[0] + obj->direction[0] * 0.5f;
                sample.y = obj->position[1] + obj->direction[1] * 0.5f;
                sample.z = obj->position[2] + obj->direction[2] * 0.5f;
                extent = bounds->extent2;
                if (extent < bounds->extent1)
                    extent = bounds->extent1;
                sample.radius = bounds->bias + extent;
                cache->visible = func_07B3A8(&sample);
            }

            if (!cache->visible)
                continue;
            sample.radius = model->scale * func_175A68(entry, &transform);
            sample.x = transform.position[0];
            sample.y = transform.position[1];
            sample.z = transform.position[2];

            visibility = func_07B460(&sample);
            if (visibility != 0) {
                float x = transform.basis[2][0];
                float y = transform.basis[2][1];
                float z = transform.basis[2][2];
                float inv_scale = 1.0f / sqrtf(x * x + y * y + z * z);

                func_034880(cursor++, model, &transform, transform.position,
                            -1, visibility, inv_scale);
                /* The outer group loop continues when this group fills the pool. */
                if (cursor == end)
                    break;
            }
        }
    }

    count = cursor - begin;
    D_002330F8.cursor += count;
    if (count > 0)
        func_035788(0, begin, count, model, &context, 0, 0);
}
