/* RAC5 role
 * Symbol: func_1C8D28
 * Name: AcquireOrRecyclePooledObject
 * Kind: descriptive
 * Subsystem: Object pool / Allocation
 * Confidence: high
 * Behavior: Asks the pool for a free object with the given variant key and
 *   template and returns it when there is one. Otherwise it finds the pool
 *   object farthest from the reference position, skipping objects whose kind
 *   byte is 3 to 5, releases it, and asks the pool again. It returns the
 *   object obtained, or 0 when no object could be recycled.
 * Evidence: func_076150 selects a free object of the pool, and func_076268
 *   and func_0763C8 are applied to the chosen object before the second
 *   request. The reference position is the vector at 0x30 of D_00221EC0; the
 *   meaning of the kind values 3 to 5 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1C8D28; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1C8D28 */
struct Body {
    float x;
    float y;
    float z;
    char pad0[0x15 - 0xC];
    unsigned char kind;
    char pad1[0x80 - 0x16];
};

struct Elem {
    char pad0[0x64];
    unsigned int flags;
    char pad1[0x80 - 0x68];
};

struct Obj {
    char pad0[0xC];
    struct Elem *elems;
    char pad1[0x30 - 0x10];
    int count;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Ref {
    char pad0[0x30];
    struct Vec3 pos;
};

extern struct Ref D_00221EC0;
extern struct Elem *func_076150(struct Obj *o, unsigned int key, void *template, int slot);
extern void func_076268(struct Elem *e, int f);
extern void func_0763C8(char *record);

struct Elem *func_1C8D28(struct Obj *o, unsigned int key, void *template)
{
    struct Elem *e;
    struct Elem *end;
    struct Elem *best;
    struct Body *p;
    struct Ref *ref;
    struct Vec3 *rp;
    float bestd;
    float dx;
    float dy;
    float dz;
    float d;

    e = func_076150(o, key, template, 0xFF);
    if (e != 0) {
        return e;
    }
    ref = &D_00221EC0;
    rp = &ref->pos;
    best = 0;
    bestd = -1.0f;
    e = o->elems;
    end = e + o->count;
    for (p = (struct Body *)((char *)e + 0x30); e != end; e++, p++) {
        if (p->kind >= 3 && p->kind <= 5) {
            continue;
        }
        dx = p->x - rp->x;
        dy = p->y - rp->y;
        dz = p->z - rp->z;
        d = dx * dx + dy * dy + dz * dz;
        if (bestd < d) {
            bestd = d;
            best = e;
        }
    }
    if (best != 0) {
        func_076268(best, 1);
        if (best->flags & 6) {
            func_0763C8((char *)best);
        }
        return func_076150(o, key, template, 0xFF);
    }
    return 0;
}
