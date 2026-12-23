/* RAC5 role
 * Symbol: func_145C00
 * Name: RegisterAndStart
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Registers the bounds of an enemy in the level grid at the
 *   position of their owner, with flags taken from the owner, its model part
 *   and its class. Then it takes the speed for the current level from the
 *   tuning table, marks the state byte as undefined and enters state 4.
 *   Returns nothing.
 * Evidence: func_0857A0 receives the pool record and the two corners of the
 *   box, as in the accepted LEVEL_18:143BA8, which uses the same registration
 *   on level start. func_144E60 is the state change of this enemy. No direct
 *   caller is known, so the moment of the call is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x145C00; one complete USA placement
 */

/* LEVEL_18.REL:0x145C00 */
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

typedef struct State {
    Bounds bounds;
    char pad_24[8];
    float speed;
    int w30;
    char pad_34[0xC];
    float scale;
    unsigned char b44;
    char pad_45[3];
} State;

struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    Model *model;
    unsigned char b44;
    unsigned char state;
    char pad_46[0xE];
    void *config;
    State *data;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char b77;
    unsigned int drawFlags;
};

extern Pool D_001DE778[];
extern int D_001D1A20;
extern float D_001D0250[][8];
static __inline__ float LevelParam(int level, int k)
{
    return D_001D0250[level][k];
}

extern void func_144E60(Obj *obj, int state);
extern void func_0857A0(Pool *pool, Bounds *bounds, float *low, float *high, unsigned int flags);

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

void func_145C00(Obj *obj)
{
    State *state = obj->data;

    Register(&state->bounds);
    state->speed = LevelParam(D_001D1A20 - 16, 1);
    obj->state = 0xFF;
    func_144E60(obj, 4);
}
