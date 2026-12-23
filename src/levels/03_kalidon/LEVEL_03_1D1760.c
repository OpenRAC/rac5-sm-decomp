/* RAC5 role
 * Symbol: func_1D1760
 * Name: HandleActorHit
 * Kind: descriptive
 * Subsystem: Actors / Hit reaction
 * Confidence: high
 * Behavior: Reacts to a hit on an actor. It returns 1 when the actor is
 *   already gone or its state ignores this kind of hit. When the configuration
 *   marks it dead it releases its pool handle, runs two cleanup calls,
 *   installs func_1D3800 as update handler and returns 3. Otherwise it
 *   subtracts the damage from the health and stores the push direction. At
 *   zero health or below it either calls func_07C468 for hit kind 11 or
 *   releases the handle and enters state 0x18, and returns 3. A surviving
 *   actor remembers the state to return to, enters state 0x17 when asked to
 *   react, and returns 2.
 * Evidence: func_0145C0 fills the push direction from the attacker,
 *   func_095488 releases a handle of the pool D_0024A578, and func_1D3088 sets
 *   the actor state. What the hit kinds and the states stand for is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D1760; one complete USA placement
 */

/* LEVEL_03.REL:0x1D1760 */
typedef struct {
    unsigned char id;
} StateId;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} SlotSet;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    char pad04[0x24];
    float health;
    char pad2C[0x14];
    Vec4 push;
    char pad50[0x29];
    unsigned char next;
    unsigned char slotIndex;
    char pad7B[2];
    unsigned char gone;
} State;

typedef struct {
    char pad00[0x2C];
    SlotSet *slots;
    char pad30[8];
    int hasHit;
    char pad3C[0x16];
    unsigned char dead;
} Config;

typedef struct {
    char pad00[0xDC];
    void (*update)(void *object);
} Handlers;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
} Type;

typedef struct {
    char pad00[0x40];
    Type *type;
    char pad44;
    StateId state;
    char pad46[2];
    Handlers *handlers;
    char pad4C[8];
    Config *config;
    State *data;
    char pad5C[8];
    int flags;
} Obj;

extern Pool D_0024A578[];
extern int rand(void);
extern void func_095488(Pool *pool, unsigned int handle);
extern void func_0741B8(void *key);
extern void func_074E18(void *key);
extern void func_1D3800(void *object);
extern void func_016F78(Obj *o, int enabled, SlotSet *slots, unsigned char index);
extern void func_07C468(Obj *o, int notify);
extern void func_0145C0(Vec4 *out, Obj *o, float *to, float *neg, Obj *other);
extern void func_1D3088(Obj *o, int state);

static __inline__ void ReleaseSlot(Pool *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095488(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void ReleaseHandle(State *s)
{
    ReleaseSlot(&D_0024A578[s->pool], &s->handle);
}

static __inline__ void ClearFlag(SlotSet *set, unsigned char index)
{
    Slot *slot = &set->slots[index];

    slot->flags &= ~4;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656613e-10f * range + low;
}

static __inline__ void SetPush(Vec4 *push, Obj *o, float *to, float *neg, Obj *other)
{
    func_0145C0(push, o, to, neg, other);
    push->w = 0.0f;
}

static __inline__ void Die(Obj *o)
{
    ReleaseHandle(o->data);
    func_1D3088(o, 0x18);
}

int func_1D1760(Obj *o, int kind, int react, float *to, float *neg, Obj *other, float damage)
{
    State *s;
    Config *p;
    StateId state;
    StateId now;

    s = o->data;
    p = o->config;
    if (s->gone)
        return 1;
    if (p->dead) {
        o->flags &= ~0x800;
        ReleaseHandle(s);
        s->gone = 1;
        func_0741B8(o);
        func_074E18(o);
        o->handlers->update = func_1D3800;
        return 3;
    }
    if (o->state.id == 8 && s->next == 4)
        return 1;
    state = o->state;
    if ((p->hasHit != 0 || state.id == 0x18 || state.id == 9) && kind != 7)
        return 1;
    if (kind == 6 && s->health > 0.0f) {
        func_016F78(o, 1, p->slots, s->slotIndex);
    } else if (kind == 7) {
        func_016F78(o, 0, p->slots, s->slotIndex);
    } else if (kind == 10) {
        func_07C468(o, 1);
        return 3;
    }
    ClearFlag(p->slots, s->slotIndex);
    s->health -= damage;
    SetPush(&s->push, o, to, neg, other);
    if (s->health <= 0.0f) {
        func_016F78(o, 0, p->slots, s->slotIndex);
        if (kind == 11)
            func_07C468(o, 1);
        else
            Die(o);
        return 3;
    }
    now = o->state;
    if (now.id == 0x17) {
        if (other == 0 || other->type->hash != 0x9707D8E6)
            return 2;
        o->state.id = s->next;
        func_1D3088(o, 0x17);
        return 2;
    }
    if (now.id == 0x10 || now.id == 0x11 || now.id == 0x15) {
        if (RandomFloat(0.0f, 3.0f) == 0.0f)
            s->next = 0x12;
        else
            s->next = 0x10;
    } else if (now.id == 9) {
        s->next = 0xE;
    } else {
        s->next = now.id;
    }
    if (react)
        func_1D3088(o, 0x17);
    return 2;
}
