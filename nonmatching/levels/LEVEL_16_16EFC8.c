/* USA LEVEL_16.REL 0x16EFC8, 600-byte body.
 * Measured pinned links 592 bytes with 128 differing words.
 * The first differing byte is at +0x10.
 * Trace the callback consumers to qualify their common pointer types, then recover bounds-helper scheduling.
 */
typedef struct Obj Obj;
typedef struct LinkManager LinkManager;

typedef struct {
    char prefix[0xc];
    unsigned int at0c, at10, at14;
    char padding18[0x10];
    float rate;
    char padding2c[8];
} ModelEntry;

typedef struct {
    char prefix[4];
    ModelEntry *entries;
    char padding08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    unsigned short handle;
    unsigned char type, pool;
    Obj *owner;
    float low[3], high[3];
    unsigned char poolChoice;
    char padding21;
    unsigned short flags;
} Bounds;

typedef struct {
    char prefix[0x2c];
    unsigned int at2c;
    LinkManager *linkManager;
} Config;

typedef struct {
    Bounds bounds;
    char padding24[0x3c];
    float speed, limit;
    unsigned char slot;
    char padding69[3];
} State;

typedef struct {
    float speed;
    char padding04[0x1c];
} LevelTuning;

typedef struct {
    char prefix[0xdc];
    void (*update)(Obj *);
} Dispatch;

struct Obj {
    char prefix[0x30];
    float position[3];
    char padding3c[4];
    Model *model;
    unsigned char modelIndex;
    char padding45[3];
    Dispatch *dispatch;
    char padding4c[8];
    Config *config;
    State *state;
    char padding5c[8];
    unsigned int flags;
    char padding68[0x10];
    unsigned int drawFlags;
};

extern Pool D_001DE3F8[];
extern int D_001D04A0;
extern LevelTuning D_001CECD0[];
extern void *memset(void *dst, int value, unsigned int size);
extern void func_1706F8(Obj *obj);
extern int func_16EFB8(Obj *obj);
extern void func_170868(Obj *obj);
extern void func_012DD0(Bounds *bounds, Obj *owner, int mode, int flags);
extern void func_085E58(Pool *pool, Bounds *bounds, float *low, float *high,
                         unsigned int flags);
extern int func_02D7E0(unsigned char *region, void *owner);
extern int func_14AF78(LinkManager *manager, Obj *key, int value, int handler,
                        void *extra, float a, float b);

static inline unsigned int renderFlags(Obj *obj)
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

static inline void worldCorner(float *out, const float *corner, const Obj *owner)
{
    out[0] = corner[0] + owner->position[0];
    out[1] = corner[1] + owner->position[1];
    out[2] = corner[2] + owner->position[2];
}

int func_16EFC8(Obj *obj)
{
    State *state = obj->state;
    Config *config = obj->config;
    Bounds *bounds = &state->bounds;
    Obj *owner;
    float low[4], high[4];
    unsigned int flags;
    unsigned int pool;

    obj->drawFlags = (obj->drawFlags & 0xfff0ffffU) | 0x20000U;
    memset(state, 0, sizeof(*state));
    obj->flags |= 0x1000U;
    obj->dispatch->update = func_1706F8;

    func_012DD0(bounds, obj, 1, 0x10);
    owner = bounds->owner;
    worldCorner(low, bounds->low, owner);
    worldCorner(high, bounds->high, owner);
    flags = renderFlags(owner);
    pool = bounds->poolChoice;
    bounds->pool = pool;
    func_085E58(&D_001DE3F8[pool], bounds, low, high, flags | bounds->flags);
    func_02D7E0((unsigned char *)config, obj);
    obj->model->entries[obj->modelIndex].rate = 0.5f;

    if (config->linkManager != 0) {
        state->slot = func_14AF78(config->linkManager, obj, (int)config,
                                 (int)func_16EFB8, (void *)func_170868, 0.7f, 1.2f);
        if (config->at2c != 0) {
            float speed = D_001CECD0[D_001D04A0 - 0x10].speed;
            state->limit = 1.5f;
            state->speed = speed;
            return 1;
        }
    }
    return 0;
}
