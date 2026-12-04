/* USA LEVEL_16.REL 0x169DE0, 628-byte body.
 * Measured pinned links 620 bytes with 137 differing words.
 * The first differing byte is at +0x4.
 * Check the callback invocation to identify its unused first argument and recover the original two-link fixup and bounds helpers.
 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char prefix[0xc];
    unsigned int at0c, at10, at14;
    char padding18[0x1c];
} ModelEntry;

typedef struct {
    char prefix[4];
    ModelEntry *entries;
    char padding08[0x37];
    unsigned char kind;
} Model;

typedef union {
    unsigned int offset;
    Obj *object;
} Link;

typedef struct {
    Link first, second;
    unsigned int index;
    unsigned char createLinks;
} Config;

typedef struct {
    unsigned short handle;
    unsigned char type, pool;
    Obj *owner;
} Bounds;

typedef struct {
    unsigned int at00;
    Bounds bounds;
    unsigned int at0c, at10, at14, at18, at1c;
} State;

struct Obj {
    char padding00[0x30];
    Vec3 position;
    char padding3c[4];
    Model *model;
    unsigned char modelIndex;
    char padding45[0xf];
    Config *config;
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[0xf];
    unsigned char at77;
};

typedef struct {
    char bytes[0x68];
} Pool;

typedef int (*LinkPredicate)(void *context, Obj *object);

extern char *D_001B48A4;
extern Pool D_001DE3F8[];
extern unsigned int func_112E00(void);
extern void func_115308(int *indices, int *count);
extern int func_16A660(void *context, Obj *object);
extern void func_159930(Obj *target, int slot, Obj *object, Vec3 *position,
                        unsigned int kind, LinkPredicate predicate,
                        unsigned int index, float scale);
extern int func_0748A0(void *low, void *high, Obj *obj);
extern void func_085E58(Pool *pool, Bounds *bounds, float *low, float *high,
                        unsigned int flags);

static inline int resolveLink(Link *link)
{
    if (link->offset) {
        Obj *object = (Obj *)(D_001B48A4 + link->offset);
        if (object->model) {
            link->object = object;
            return 1;
        }
        link->object = 0;
    }
    return 0;
}

static inline unsigned int boundsFlags(Obj *obj)
{
    unsigned int objectFlags = obj->flags;
    Model *model = obj->model;
    ModelEntry *entry = &model->entries[obj->modelIndex];
    unsigned int flags = (objectFlags & 0x1420U) | (entry->at0c ? 0x81U : 1U);

    if (entry->at10)
        flags |= 0x100U;
    if (entry->at14)
        flags |= 0x200U;
    if (model->kind == 1)
        flags |= 0x800U;
    if (objectFlags & 8U)
        flags |= 0x400U;
    return flags;
}

int func_169DE0(Obj *obj)
{
    State *state = obj->data;
    Config *config = obj->config;
    unsigned int flags;
    float low[4], high[4];

    state->at0c = 0;
    state->at00 = 0;
    state->at1c = 0;
    if (func_112E00())
        return -1;
    if (!resolveLink(&config->first) || !resolveLink(&config->second))
        return 0;
    if (config->createLinks) {
        int indices[2];
        int count;
        unsigned int i;
        func_115308(indices, &count);
        for (i = 0; i < (unsigned int)count; ++i) {
            func_159930(config->second.object, indices[i], obj, &obj->position,
                        0x4f, func_16A660, config->index, 1.3f);
        }
    }

    state->at10 = 0;
    state->at14 = 0;
    state->at18 = 0;
    obj->at77 = 0x20;
    state->bounds.type = 2;
    state->bounds.owner = obj;
    state->bounds.handle = 0xffffU;
    flags = boundsFlags(obj);
    if (func_0748A0(low, high, state->bounds.owner)) {
        int pool = 8.0f < high[0] - low[0] || 8.0f < high[2] - low[2];
        state->bounds.pool = pool;
        func_085E58(&D_001DE3F8[pool], &state->bounds, low, high, flags);
    }
    return 1;
}
