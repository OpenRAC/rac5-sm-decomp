/* USA LEVEL_16.REL 0x158A98, 432-byte body.
 * Measured pinned links 444 bytes with 107 differing words.
 * The first differing byte is at +0x0.
 * Recover the shared bounds-registration helper and the packed bindings of its module-local calls.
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
    float scaleX, scaleZ;
    unsigned char mode, type, option;
} Config;

typedef struct {
    unsigned short handle;
    unsigned char type, pool;
    Obj *owner;
    unsigned int at08, at0c, at10;
} State;

struct Obj {
    char prefix[0x40];
    Model *model;
    unsigned char modelIndex, state;
    char padding46[0xe];
    Config *config;
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[0xf];
    unsigned char at77;
};

extern Pool D_001DE3F8[];
extern unsigned int func_112E00(void);
extern int func_112A88(int mode, int type, int option);
extern int func_0748A0(void *low, void *high, void *obj);
extern void func_085E58(Pool *pool, State *state, float *low, float *high,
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

int func_158A98(Obj *obj)
{
    State *state = obj->data;
    Config *config = obj->config;

    state->at08 = 0;
    state->at0c = 0;
    state->at10 = 0;
    if (func_112E00())
        obj->state = 1;
    if (func_112A88(config->mode, config->type, config->option))
        return -1;

    config->scaleX *= 0.03333333507180214f;
    config->scaleZ *= 0.03333333507180214f;

    if (!obj->state) {
        obj->flags |= 0x20U;
    } else {
        float low[4], high[4];
        unsigned int flags;

        state->type = 2;
        state->handle = 0xffff;
        state->owner = obj;
        flags = boundsFlags(obj);
        if (func_0748A0(low, high, obj)) {
            int pool = 8.0f < high[0] - low[0] || 8.0f < high[2] - low[2];
            state->pool = pool;
            func_085E58(&D_001DE3F8[pool], state, low, high, flags);
        }
    }

    obj->at77 = 0x40;
    return 1;
}
