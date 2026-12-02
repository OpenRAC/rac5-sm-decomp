/* USA LEVEL_18.REL 0x143BA8, 572-byte body.
 * Measured pinned links 556 bytes with 116 differing words.
 * The first differing byte is at +0x58.
 * Recover the original bounds registration helper and its flag-scheduling order before changing the compiler route.
 */
typedef struct Obj Obj;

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
    char prefix[0x29];
    unsigned char mode;
    char padding2a[6];
    unsigned int enabled;
    char padding34[5];
    unsigned char forceMode;
} Config;

typedef struct {
    Bounds bounds;
    char padding24[8];
    float speed;
    unsigned int at30;
    char padding34[0xc];
    float scale;
    unsigned char at44;
    char padding45[3];
} State;

typedef struct {
    float value0, speed;
    char padding08[0x18];
} LevelTuning;

struct Obj {
    char prefix[0x30];
    float position[3];
    char padding3c[4];
    Model *model;
    unsigned char modelIndex, state;
    char padding46[0xe];
    Config *config;
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[0xf];
    unsigned char at77;
    unsigned int drawFlags;
};

extern Pool D_001DE778[];
extern int D_001D1A20;
extern LevelTuning D_001D0250[];
extern void *memset(void *dst, int value, unsigned int size);
extern void func_012E40(Bounds *bounds, Obj *owner, int mode, int flags);
extern int func_02CD90(unsigned char *region, void *owner);
extern void func_0857A0(Pool *pool, Bounds *bounds, float *low, float *high,
                         unsigned int flags);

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

int func_143BA8(Obj *obj)
{
    State *state = obj->data;
    Config *config = obj->config;
    Bounds *bounds = &state->bounds;
    Obj *owner;
    float low[4], high[4];
    unsigned int flags;
    unsigned int pool;

    obj->drawFlags = (obj->drawFlags & 0xfff0ffffU) | 0x20000U;
    memset(state, 0, sizeof(*state));
    if (obj->state >= 3 || !func_02CD90((unsigned char *)config, obj) || !config->enabled)
        return 0;

    func_012E40(bounds, obj, 1, 0x1010);
    owner = bounds->owner;
    worldCorner(low, bounds->low, owner);
    worldCorner(high, bounds->high, owner);
    flags = renderFlags(owner);
    pool = bounds->poolChoice;
    bounds->pool = pool;
    func_0857A0(&D_001DE778[pool], bounds, low, high, flags | bounds->flags);
    obj->at77 = 0x4b;
    obj->model->entries[obj->modelIndex].rate = 1.0f;
    if (config->forceMode)
        config->mode = 3;

    state->scale = 3.0f;
    state->speed = D_001D0250[D_001D1A20 - 0x10].speed;
    state->at44 = 0xff;
    state->at30 = 0;
    return 1;
}
