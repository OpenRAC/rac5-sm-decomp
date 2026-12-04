/* USA LEVEL_02.REL 0x1B6550. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 248/256 bytes, 41 differing words.
 * First differing word +0x18.
 * Reopen when evidence supports this next step.
 * Recover the selected-index and predicate live ranges across the outer sentinel guard and inlined slot check.
 */
/* LEVEL_02:0x1B6550 -- returns 1 when the actor's tracked target is valid and within 25 units on the ground plane. */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;
typedef struct Tgt {
    char pad0[0x30];
    Vec4 pos;
    char pad40[0x64 - 0x40];
    unsigned int f64;
} Tgt;
typedef struct Slot {
    Tgt *tgt;
    char pad4[12];
} Slot;
typedef struct Owner {
    char pad0[0x54];
    Slot *slots;
} Owner;
typedef struct Ctx {
    char pad0[0x2C];
    void *f2C;
    char pad30[0x30];
    Owner *targets;
    char pad64[5];
    unsigned char selected;
} Ctx;
typedef struct Actor {
    char pad0[0x30];
    float x;
    char pad34[4];
    float z;
    char pad3C[0x54 - 0x3C];
    Ctx *f54;
} Actor;
extern int func_08B060(void *a, float *p);

static __inline__ unsigned char IsValid(Owner *o, unsigned char idx)
{
    unsigned char ok = 0;
    if (idx != 0xFF) {
        Tgt *t = o->slots[idx].tgt;
        if (t != 0) {
            if (t->f64 & 0x20)
                ok = 0;
            else
                ok = 1;
        }
    }
    return ok;
}

int func_1B6550(Actor *a)
{
    Ctx *c;
    Owner *o;
    unsigned int idx;
    Tgt *t;
    float pos[4];
    float dx;
    float dz;

    c = a->f54;
    idx = c->selected;
    if (idx == 0xFF)
        return 0;
    o = c->targets;
    if (!IsValid(o, idx))
        return 0;
    t = o->slots[idx].tgt;
    pos[0] = t->pos.x;
    pos[1] = t->pos.y;
    pos[2] = t->pos.z;
    pos[3] = t->pos.w;
    if (func_08B060(c->f2C, pos) == 0)
        return 0;
    dx = a->x - pos[0];
    dz = a->z - pos[2];
    return dx * dx + dz * dz <= 625.0f;
}
