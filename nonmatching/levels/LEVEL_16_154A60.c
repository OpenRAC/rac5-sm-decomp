/* USA LEVEL_16.REL 0x154A60, 584-byte body.
 * Measured pinned links 588 bytes with 126 differing words.
 * The first differing byte is at +0x0.
 * Recover the original object-state and bounds temporary lifetimes before retrying the initializer.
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
    char prefix[0xdc];
    void (*update)(Obj *);
} Dispatch;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    float value0, value4, value8;
    char padding0c[0x14];
} LevelTuning;

typedef struct {
    unsigned int linked;
    unsigned char region[0x2c];
    unsigned int enabled;
} Config;

typedef struct {
    unsigned int at00;
    char padding04[0xa];
    unsigned char type, pool;
    Obj *owner;
    unsigned int at14;
    char padding18[0x48];
    float tuning;
    unsigned int at64;
    char padding68[0xc];
} State;

struct Obj {
    char prefix[0x30];
    float position[3];
    char padding3c[4];
    Model *model;
    unsigned char modelIndex, state;
    char padding46[2];
    Dispatch *dispatch;
    char padding4c[8];
    Config *config;
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[0x10];
    unsigned int drawFlags;
};

extern Pool D_001DE3F8[];
extern LevelTuning D_001CECD0[];
extern int D_001D04A0;
extern void *memset(void *dst, int value, unsigned int size);
extern void func_1565B0(Obj *obj);
extern int func_02D7E0(unsigned char *region, void *owner);
extern int func_013A40(float *position, float *out, int checkGround, float range);
extern int func_0748A0(void *low, void *high, void *obj);
extern void func_086158(Pool *pool, State *state, float *low, float *high,
                         unsigned int flags);
extern void func_156D88(Obj *obj);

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

int func_154A60(Obj *obj)
{
    State *state = obj->data;
    Config *config = obj->config;
    float low[4], high[4];
    unsigned int flags;

    memset(state, 0, sizeof(*state));
    obj->drawFlags = (obj->drawFlags & 0xfff0ffffU) | 0x20000U;
    obj->dispatch->update = func_1565B0;
    state->at64 = 0;

    if (obj->state >= 5 || (config->enabled && !func_02D7E0(config->region, obj)) ||
        !config->linked)
        return 0;

    func_013A40(obj->position, 0, 1, 0.5f);
    obj->flags |= 0x1000U;
    state->type = 2;
    state->owner = obj;
    state->at14 = 0;
    state->at00 = 0;
    flags = boundsFlags(obj) | 0x10U;
    if (func_0748A0(low, high, obj)) {
        int pool = 8.0f < high[0] - low[0] || 8.0f < high[2] - low[2];
        state->pool = pool;
        func_086158(&D_001DE3F8[pool], state, low, high, flags);
    }

    func_156D88(obj);
    obj->model->entries[obj->modelIndex].rate = 1.1f;
    obj->flags |= 0x1000000U;
    state->tuning = D_001CECD0[D_001D04A0 - 0x10].value8;
    return 1;
}
