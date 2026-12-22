/* RAC5 role
 * Symbol: func_154A60
 * Name: ActivateRobotTorsoB
 * Kind: descriptive
 * Subsystem: Objects / TMRobotTorsoB
 * Confidence: high
 * Behavior: Start handler of the multiplayer object TMRobotTorsoB. It clears
 *   the object state, installs func_1565B0 as an update function and returns 0
 *   when the object state is 5 or more, the object has no start region, the
 *   region test func_02D7E0 fails or no link is set. Otherwise it places the
 *   object on the ground, registers its bounds in the near or far collision
 *   pool, sets the model rate to 1.1, stores the third tuning value of the
 *   current level row and returns 1.
 * Evidence: The function is the first entry of the callback table that
 *   starts with the name TMRobotTorsoB. func_0748A0 gives the bounds and
 *   func_086158 adds the pool entry; the level number in D_001D04A0 selects a
 *   row of D_001CECD0 (level 16 is row 0). The meaning of the tuning value and
 *   of the link word is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x154A60; one complete USA placement
 */

/* LEVEL_16.REL:0x154A60 */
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
    float values[8];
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
extern int D_001D04A0[];
extern void *memset(void *dst, int value, unsigned int size);
extern void func_1565B0(Obj *obj);
extern int func_02D7E0(unsigned char *region, void *owner);
extern int func_013A40(float *position, float *out, int checkGround, float range);
extern int func_0748A0(void *low, void *high, void *obj);
extern void func_086158(Pool *pool, State *state, float *low, float *high,
                         unsigned int flags);
extern void func_156D88(Obj *obj);

static __inline__ int IsFar(float *low, float *high)
{
    float dx = high[0] - low[0];
    float dz = high[2] - low[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Register(Obj *obj, State *state)
{
    float low[4];
    float high[4];
    ModelEntry *entry;
    unsigned int base;
    unsigned int plain;
    unsigned int bits;
    unsigned int flags;

    state->type = 2;
    state->owner = obj;
    state->at14 = 0;
    state->at00 = 0;
    entry = &obj->model->entries[obj->modelIndex];
    base = obj->flags & 0x1420U;
    plain = base | 1;
    bits = base | 0x81U;
    if (entry->at0c == 0)
        bits = plain;
    if (entry->at10)
        bits |= 0x100U;
    if (entry->at14)
        bits |= 0x200U;
    if (obj->model->kind == 1)
        bits |= 0x800U;
    if ((obj->flags >> 3) & 1)
        bits |= 0x400U;
    flags = bits | 0x10U;
    if (func_0748A0(low, high, obj)) {
        int pool = IsFar(low, high);

        state->pool = pool;
        func_086158(&D_001DE3F8[pool], state, low, high, flags);
    }
}

static __inline__ float TuningValue(int level, int column)
{
    return D_001CECD0[level].values[column];
}

int func_154A60(Obj *obj)
{
    State *state = obj->data;
    Config *config = obj->config;

    memset(state, 0, sizeof(*state));
    obj->drawFlags = (obj->drawFlags & 0xfff0ffffU) | 0x20000U;
    obj->dispatch->update = func_1565B0;
    state->at64 = 0;

    if (obj->state >= 5)
        return 0;
    if (config->enabled == 0)
        return 0;
    if (func_02D7E0(config->region, obj) == 0)
        return 0;
    if (config->linked == 0)
        return 0;

    func_013A40(obj->position, 0, 1, 0.5f);
    obj->flags |= 0x1000U;
    Register(obj, state);
    func_156D88(obj);
    obj->model->entries[obj->modelIndex].rate = 1.1f;
    obj->flags |= 0x1000000U;
    state->tuning = TuningValue(D_001D04A0[0] - 16, 2);
    return 1;
}
