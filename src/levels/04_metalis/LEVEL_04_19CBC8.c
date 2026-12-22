/* RAC5 role
 * Symbol: func_19CBC8
 * Name: IsSpaceAboveObjectClear
 * Kind: descriptive
 * Subsystem: Collision / Clearance test
 * Confidence: medium
 * Behavior: Returns 0 when the state byte is 1. Otherwise queries a radius
 *   of 0.27 at 0.47 units above the object and returns 1 when nothing is
 *   found.
 * Evidence: Bit 3 of the object's table entry is set only around the
 *   func_01BEB0 call, which suggests that it hides the object from its own
 *   query. The query's mask values are not decoded.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x19CBC8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x19CBC8 */
struct V3 {
    float x;
    float y;
    float z;
};

struct Ent {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
};

struct Tbl {
    char pad00[0x64];
    struct Ent *ents;
};

struct Sub {
    unsigned short id;
    char pad02;
    unsigned char b3;
};

struct Info {
    char pad00[8];
    struct Sub sub;
};

struct Obj {
    char pad00[0x30];
    struct V3 pos;
    char pad3C[0xA];
    unsigned char b46;
    char pad47[0x11];
    struct Info *info;
};

extern struct Tbl D_00249EF8[];
extern void *func_01BEB0(float r, struct V3 *pos, int a, int b, int mask, int index);

static __inline__ void Copy3(struct V3 *d, struct V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int func_19CBC8(struct Obj *o)
{
    struct V3 v;
    struct V3 *p;
    struct Info *s;
    struct Sub *q;
    int r;

    if (o->b46 == 1) {
        return 0;
    }
    Copy3(&v, &o->pos);
    v.y += 0.47000003f;
    s = o->info;
    q = &s->sub;
    if (q->id != 0xFFFF) {
        ((struct Ent *)((char *)D_00249EF8[q->b3].ents + (q->id << 4)))->flags |= 8;
    }
    r = func_01BEB0(0.27f, &v, 0xA9, 0x81, 0xFFFF, 0) != 0;
    if (q->id != 0xFFFF) {
        ((struct Ent *)((char *)D_00249EF8[q->b3].ents + (q->id << 4)))->flags &= ~8;
    }
    return !r;
}
