/* USA LEVEL_17.REL 0x14F590, 520-byte body.
 * Measured pinned links 528 bytes with 124 differing words.
 * The first differing byte is at +0x14.
 * Recover the original unsigned phase conversion and state-store scheduling before trying the division-padding route again.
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
    unsigned int at00;
    char padding04[0xa];
    unsigned char type, pool;
    Obj *owner;
    unsigned int at14;
} Handle;

typedef struct {
    char prefix[0x10];
    float at10, at14;
    char padding18[0x1c];
    Handle bounds;
    char padding4c[0x1c];
} State;

struct Obj {
    char prefix[0x30];
    float position[3];
    char padding3c[4];
    Model *model;
    unsigned char modelIndex;
    char padding45[0x13];
    State *data;
    char padding5c[8];
    unsigned int flags;
    int at68;
    char padding6c[4];
    float timer;
    unsigned short at74;
    char padding76;
    unsigned char at77;
};

extern Pool D_001CF6F8[];
extern unsigned int D_001B11C4;
extern void *memset(void *dst, int value, unsigned int size);
extern int func_074FD0(void *low, void *high, void *obj);
extern void func_086B98(Pool *pool, Handle *state, float *low, float *high,
                         unsigned int flags);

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

int func_14F590(Obj *obj)
{
    State *state = obj->data;
    Handle *bounds = &state->bounds;
    float low[4], high[4];
    unsigned int flags;

    memset(state, 0, sizeof(*state));
    obj->position[1] += 1.0f;
    bounds->type = 2;
    bounds->owner = obj;
    bounds->at14 = 0;
    bounds->at00 = 0;
    flags = boundsFlags(obj) | 0x1000U;
    if (func_074FD0(low, high, bounds->owner)) {
        int pool = 8.0f < high[0] - low[0] || 8.0f < high[2] - low[2];
        bounds->pool = pool;
        func_086B98(&D_001CF6F8[pool], bounds, low, high, flags);
    }

    obj->at74 = 1;
    state->at10 = 1.0f;
    state->at14 = 1.0f;
    ++D_001B11C4;
    obj->timer = 0.5f / (float)D_001B11C4;
    D_001B11C4 %= 20U;
    obj->at77 = 0x40;
    obj->at68 = -1;
    return 1;
}
