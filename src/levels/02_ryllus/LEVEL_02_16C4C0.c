/* RAC5 role
 * Symbol: func_16C4C0
 * Name: CollectActiveSlots
 * Kind: inferred
 * Subsystem: Actor slots / Update
 * Confidence: medium
 * Behavior: Goes through the eight 28-byte slots of the base record. For
 *   each slot with an entity it copies the entity's position to the next
 *   output record and calls the entity's update method with the time step.
 *   Unless the entity's flags contain one of the bits 0xE, the record is kept:
 *   it stores the slot, its index and a zero, clears a slot byte, and for a
 *   named class also stores a second position raised by one of two slot
 *   heights. It stores the output index of the slot that matches the marked
 *   index and returns the number of records.
 * Evidence: The method at offset 0x1C of the entity's class takes the entity
 *   and a float. The name pointer tested here is in the class row selected by
 *   the entity's kind byte. The purpose of the raised position is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16C4C0; one complete USA placement
 */

/* LEVEL_02.REL:0x16C4C0 */
typedef unsigned char u8;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad00[0xC];
    u8 *name;
    char pad10[0x24];
} Row;

typedef struct Ent Ent;

typedef struct {
    char pad00[4];
    Row *rows;
    char pad08[0x14];
    void (*update)(Ent *self, float dt);
} Cls;

struct Ent {
    char pad00[0x30];
    Vec4 pos;
    Cls *cls;
    u8 kind;
    char pad45[0x1F];
    unsigned int flags;
};

typedef struct {
    Ent *ent;
    char pad04[0xC];
    float f10;
    float f14;
    u8 sel;
    u8 clear;
    char pad1A[2];
} Slot;

typedef struct {
    Slot slots[8];
    char padE0[0x2C];
    u8 mark;
} Base;

typedef struct {
    Slot *slot;
    Vec4 pos;
    Vec4 label;
    float f24;
    int index;
} Rec;

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int func_16C4C0(Base *base, Rec *out, u8 *mark, float dt)
{
    u8 i;
    int n = 0;
    Slot *s;
    Ent *e;
    Rec *r;

    for (i = 0; i < 8; i++) {
        s = &base->slots[i];
        e = s->ent;
        if (i == base->mark) {
            *mark = n;
        }
        if (e == 0) {
            continue;
        }
        Copy4(&out[n].pos, &e->pos);
        e->cls->update(e, dt);
        if (e->flags & 0xE) {
            continue;
        }
        r = &out[n];
        r->index = i;
        r->slot = s;
        r->f24 = 0;
        s->clear = 0;
        if (e->cls->rows[e->kind].name != 0 && *e->cls->rows[e->kind].name != 0) {
            Vec4 *l = &r->label;

            if (r->slot->sel & 1) {
                l->w = base->slots[i].f10;
            } else {
                l->w = base->slots[i].f14;
            }
            Copy3((Vec3 *)l, (Vec3 *)&e->pos);
            l->y += l->w;
        }
        n++;
    }
    return n;
}
