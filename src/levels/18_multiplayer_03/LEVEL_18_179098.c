/* RAC5 role
 * Symbol: func_179098
 * Name: ShockSoldierMP_Activate
 * Kind: descriptive
 * Subsystem: Enemies / Shock soldier (multiplayer)
 * Confidence: high
 * Behavior: Starts a multiplayer shock soldier: clears its 180-byte state,
 *   returns 0 when the subtype or the configuration is not usable, enters its
 *   box into the grid unless the configuration excludes it, sets the animation
 *   rate, scale, level speed and update handler, registers it with its spawner
 *   and returns 1.
 * Evidence: Installed as the ShockSoldierMP::activate callback; func_012E40
 *   and func_0857A0 build and register the box, the speed comes from the table
 *   D_001D0250 indexed by the current level D_001D1A20, and func_1496F0
 *   returns the slot kept in the state. The meaning of the two float weights
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x179098; one complete USA placement
 */

/* LEVEL_18.REL:0x179098 */
typedef struct Obj Obj;

typedef struct Ent {
    char pad_00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x10];
    float rate;
    char pad_2C[8];
} Ent;

typedef struct Model {
    char pad_00[4];
    Ent *ents;
    char pad_08[0x37];
    unsigned char b3F;
} Model;

typedef struct Pool {
    char pad[0x68];
} Pool;

typedef struct Controller {
    char pad_00[0xDC];
    void (*update)(Obj *o);
} Controller;

typedef struct Bounds {
    unsigned short handle;
    unsigned char type;
    unsigned char pool;
    Obj *owner;
    float low[3];
    float high[3];
    unsigned char poolChoice;
    unsigned char pad_21;
    unsigned short flags;
} Bounds;

typedef struct Config {
    char pad_00[0x29];
    unsigned char mode;
    char pad_2A[2];
    Obj *spawner;
    int enabled;
    unsigned char pad_34;
    unsigned char forceMode;
    unsigned char unlisted;
} Config;

typedef struct State {
    Bounds bounds;
    char pad_24[8];
    float speed;
    char pad_30[0x28];
    int effects[4];
    char pad_68[0x30];
    float scale;
    float range[3];
    int target;
    unsigned char slot;
    unsigned char pad_AD[2];
    unsigned char fade;
    unsigned char pad_B0;
    unsigned char pending;
    char pad_B2[2];
} State;

struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    Model *model;
    unsigned char b44;
    unsigned char state;
    char pad_46[2];
    Controller *controller;
    char pad_4C[8];
    Config *config;
    State *data;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char b77;
    unsigned int drawFlags;
};

extern Pool D_001DE778[];
typedef struct { int id; } CurrentLevel;
extern CurrentLevel D_001D1A20;
extern float D_001D0250[][8];

extern void *memset(void *dst, int value, unsigned int size);
extern void func_012E40(Bounds *bounds, Obj *owner, int mode, int flags);
extern int func_02CD90(Config *config, Obj *obj);
extern void func_0857A0(Pool *pool, Bounds *bounds, float *low, float *high, unsigned int flags);
extern int func_179088(Obj *obj);
extern void func_17A9D0(Obj *obj);
extern void func_17AC40(Obj *obj);
extern int func_1496F0(Obj *spawner, Obj *obj, Config *config, int (*target)(Obj *), void (*update)(Obj *), float a, float b);
extern void func_1895B0(Obj *obj, float *range);

static __inline__ float LevelParam(int level, int k)
{
    return D_001D0250[level][k];
}

static __inline__ void Add3(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ unsigned int GridFlags(Obj *o)
{
    Ent *ent = &o->model->ents[o->b44];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (ent->w0C == 0) {
        fl = alt;
    }
    if (ent->w10 != 0) {
        fl |= 0x100;
    }
    if (ent->w14 != 0) {
        fl |= 0x200;
    }
    if (o->model->b3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    return fl;
}

static __inline__ void Spawn(Bounds *b, float *lo, float *hi, unsigned int flags, int pool)
{
    b->pool = pool;
    func_0857A0(&D_001DE778[pool], b, lo, hi, flags);
}

static __inline__ void Register(Bounds *b)
{
    float low[4];
    float high[4];
    Obj *owner = b->owner;

    Add3(low, b->low, owner->pos);
    Add3(high, b->high, owner->pos);
    Spawn(b, low, high, GridFlags(owner) | b->flags, b->poolChoice);
}

int func_179098(Obj *obj)
{
    State *state;
    Config *config;
    unsigned int i;

    state = obj->data;
    config = obj->config;
    obj->drawFlags = (obj->drawFlags & 0xFFF0FFFF) | 0x20000;
    memset(state, 0, sizeof(State));
    if (obj->state >= 2) {
        return 0;
    }
    if (!func_02CD90(config, obj)) {
        return 0;
    }
    if (config->enabled == 0) {
        return 0;
    }
    func_012E40(&state->bounds, obj, 1, 0x1010);
    if (config->unlisted == 0 && obj->state != 0x11) {
        Register(&state->bounds);
    }
    obj->b77 = 0x1E;
    obj->model->ents[obj->b44].rate = 0.6f;
    obj->controller->update = func_17A9D0;
    state->scale = 3.0f;
    state->fade = 0;
    state->pending = 0;
    state->speed = LevelParam(D_001D1A20.id - 16, 1);
    state->slot = 0xFF;
    for (i = 0; i < 4; i++) {
        state->effects[i] = 0;
    }
    obj->controller->update = func_17A9D0;
    if (config->forceMode != 0) {
        config->mode = 3;
    }
    state->slot = func_1496F0(config->spawner, obj, config, func_179088, func_17AC40, 0.5f, 0.75f);
    func_1895B0(obj, state->range);
    return 1;
}
