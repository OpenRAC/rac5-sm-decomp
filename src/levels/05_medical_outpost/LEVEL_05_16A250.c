/* RAC5 role
 * Symbol: func_16A250
 * Name: HandleStunEvent
 * Kind: inferred
 * Subsystem: Objects / Enemy reactions
 * Confidence: medium
 * Behavior: Reacts to an event on an object with a stun time. State 14
 *   accepts only event 7, event 10 finishes the object at once, and events 6
 *   and 7 switch the marker of its pool slot on or off. The time is then
 *   reduced by the given amount. While time is left, the object may change to
 *   state 18 after 1.5 units and the result is 2. When the time has run out,
 *   the slot is freed, the push direction is stored from the argument or as
 *   the reverse of the forward axis, the proxy node is unlinked and the object
 *   finishes or changes to state 14; the result is 3.
 * Evidence: func_016758 sets the marker bit of the slot in the pool,
 *   func_15FDA0 deactivates the slot, func_16A128 releases the object and
 *   func_16A9E8 changes the state. The class of the object and the names of
 *   the events are not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16A250; one complete USA placement
 */

/* LEVEL_05.REL:0x16A250 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad0[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    Slot slots[12];
    char pad150[8];
    unsigned char active;
} SlotTable;

typedef struct {
    char pad0[0x58];
    SlotTable *table;
} Pool;

typedef struct {
    char pad0[0x2C];
    Pool *pool;
} Desc;

typedef struct Node Node;

struct Node {
    Node *next;
    char pad4[0x10];
    Node *prev;
};

typedef struct {
    Node node;
    char pad18[0x10];
    Vec3 push;
    float stun;
    float recovery;
    char pad3C[0x90 - 0x3C];
    unsigned char slot;
} State;

typedef struct {
    char pad0[0x20];
    Vec3 forward;
    char pad2C[0x45 - 0x2C];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    Desc *desc;
    State *state;
    char pad5C[8];
    int flags;
} Obj;

extern void *memset(void *p, int c, unsigned int n);
extern void func_016758(Obj *o, int enabled, Pool *pool, unsigned char index);
extern void func_15FDA0(Pool *p, int index);
extern void func_16A128(Obj *o);
extern void func_16A9E8(Obj *o, int mode);

static __inline__ int Pool_IsActive(Pool *pool, int index)
{
    return pool->table->slots[index].flags & 1;
}

static __inline__ void Pool_Free(Pool *pool, int index)
{
    SlotTable *table = pool->table;
    Slot *slot = &table->slots[index];

    if (slot->flags & 1) {
        table->active--;
    }
    memset(slot, 0, sizeof(Slot));
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ void Unlink(Node *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

int func_16A250(Obj *o, int event, float dt, int allowed, const Vec3 *position, const Vec3 *direction)
{
    Desc *d = o->desc;
    State *s = o->state;

    if (o->mode == 0xE && event != 7)
        return 0;
    if (event == 10) {
        func_16A128(o);
        return 3;
    }
    if (event == 6 && s->stun > 0.0f) {
        func_016758(o, 1, d->pool, s->slot);
    } else if (event == 7) {
        func_016758(o, 0, d->pool, s->slot);
    }
    s->stun -= dt;
    if (s->stun <= 0.0f) {
        func_016758(o, 0, d->pool, s->slot);
        if (s->slot != 0xFF) {
            if (Pool_IsActive(d->pool, s->slot)) {
                func_15FDA0(d->pool, s->slot);
            }
            Pool_Free(d->pool, s->slot);
            s->slot = 0xFF;
            o->flags &= ~0x10;
            o->flags &= ~0x20;
        }
        if (direction != 0)
            Copy(&s->push, direction);
        else
            Negate(&s->push, &o->forward);
        Unlink(&s->node);
        if (event == 11)
            func_16A128(o);
        else
            func_16A9E8(o, 0xE);
        return 3;
    }
    if (o->mode != 0x12 && s->recovery >= 1.5f && allowed) {
        func_16A9E8(o, 0x12);
        s->recovery = 0.0f;
    }
    return 2;
}
