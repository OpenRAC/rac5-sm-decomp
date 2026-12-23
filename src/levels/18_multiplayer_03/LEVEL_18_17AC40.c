/* RAC5 role
 * Symbol: func_17AC40
 * Name: RespawnShockSoldier
 * Kind: descriptive
 * Subsystem: Enemies / Shock soldier
 * Confidence: medium
 * Behavior: Puts a multiplayer shock soldier back into play. It sets a delay
 *   of 3, clears two state bytes, reads a speed for the current level from
 *   D_001D0250 and sets the scale vector with func_1895B0. It then files the
 *   bounds of the actor in the collision grid with flags derived from its
 *   model, sets the mode byte to 0xFF, clears four contact slots and enters
 *   state 7 with func_17A3F0. Returns nothing.
 * Evidence: The activate callback of ShockSoldierMP at LEVEL_18:0x179098
 *   hands this function to its spawner as a callback, and func_17A3F0 is the
 *   accepted state change of the same enemy. The meaning of the two bytes and
 *   of the delay is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x17AC40; one complete USA placement
 */

/* LEVEL_18.REL:0x17AC40 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x0C];
    void *mesh;
    void *bones;
    void *skin;
    char pad_18[0x1C];
} Part;

typedef struct {
    int pad_00;
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct State State;

typedef struct Actor {
    char pad_00[0x30];
    Vec3 position;
    float scale;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad_46[0x12];
    State *state;
    char pad_5C[0x08];
    unsigned int flags;
} Actor;

typedef struct {
    char pad_00[0x03];
    unsigned char filed;
    Actor *owner;
    Vec3 low;
    Vec3 high;
    unsigned char grid;
    char pad_21;
    unsigned short flags;
} Proxy;

struct State {
    Proxy proxy;
    char pad_24[0x08];
    float speed;
    char pad_30[0x28];
    int contacts[4];
    char pad_68[0x30];
    float delay;
    Vec3 scale;
    char pad_A8[0x07];
    unsigned char hidden;
    char pad_B0;
    unsigned char shown;
};

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    int value;
} Level;

extern Level D_001D1A20;
extern float D_001D0250[][8];
extern Grid D_001DE778[];

extern void func_1895B0(Actor *actor, Vec3 *scale);
extern void func_0857A0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_17A3F0(Actor *actor, unsigned char mode);

static inline float GetTuning(int column)
{
    return D_001D0250[D_001D1A20.value - 16][column];
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int ProxyFlags(Actor *o)
{
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    bits = (o->flags & 0x1420) | 1 | (part->mesh ? 0x80 : 0);
    if (part->bones != 0) {
        bits |= 0x100;
    }
    if (part->skin != 0) {
        bits |= 0x200;
    }
    if (o->model->kind == 1) {
        bits |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        bits |= 0x400;
    }
    return bits;
}

static inline void Link(Proxy *proxy, Vec3 *low, Vec3 *high, int grid, unsigned int flags)
{
    proxy->filed = grid;
    func_0857A0(&D_001DE778[grid], proxy, low, high, flags);
}

static inline void Update(Proxy *proxy)
{
    Actor *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    Link(proxy, &low, &high, proxy->grid, ProxyFlags(owner) | proxy->flags);
}

void func_17AC40(Actor *actor)
{
    State *state = actor->state;
    unsigned int i;

    state->delay = 3.0f;
    state->hidden = 0;
    state->shown = 0;
    state->speed = GetTuning(1);
    func_1895B0(actor, &state->scale);
    Update(&state->proxy);
    actor->mode = 0xFF;
    for (i = 0; i < 4; i++) {
        state->contacts[i] = 0;
    }
    func_17A3F0(actor, 7);
}
