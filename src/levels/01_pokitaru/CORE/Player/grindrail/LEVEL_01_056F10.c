/* RAC5 role
 * Symbol: func_056F10
 * Name: BuildGrindRailTable
 * Kind: descriptive
 * Subsystem: Moby / Grind rail
 * Confidence: high
 * Behavior: Finds the object class record with key 0x4D4E4415 in the level
 *   data and allocates one 52-byte entry per instance. For every instance that
 *   has a path, and whose first direction can be computed, it builds an
 *   orthonormal frame along the path, stores the first path point shifted by a
 *   constant offset in that frame, and links the instance. It stores the table
 *   in D_001F4830 and the number of entries in D_001F482C.
 * Evidence: The key belongs to GrindrailController in the class callback
 *   table. func_056DE8 returns the first path direction, func_127598 is the
 *   accepted look-at helper that builds two perpendicular vectors, func_126078
 *   transforms the offset D_0020E928, and func_10F7A0 is the level allocator.
 *   The type of the instance records is partly inferred.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x056F10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x056F10 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Q {
    char pad[4];
    Vec3 *vec;
} Q;

typedef struct Q2 {
    char pad[0x10];
    Q *q;
} Q2;

typedef struct Item {
    char pad[0x54];
    Q2 *q2;
    char pad2[0x80 - 0x58];
} Item;

typedef struct Rec {
    char pad[0xC];
    Item *items;
    char pad2[0x24 - 0x10];
    unsigned int magic;
    char pad3[0x30 - 0x28];
    int n;
    char pad4[0x44 - 0x34];
} Rec;

typedef struct Ctx {
    char pad[0x34];
    Rec *recs;
    unsigned int count;
} Ctx;

typedef struct Out {
    Vec3 p0;
    Vec3 p1;
    Vec3 c;
    Vec3 d;
    Item *item;
} Out;

extern Ctx *D_00206D90;
extern int D_001F482C[1];
extern Out *D_001F4830;
extern char D_0020E858[];
extern const Vec3 D_0020E928;

extern void *func_10F7A0(int size, int a, char *file, int line);
extern int func_056DE8(Vec3 *out, Q2 *src, int a, float f);
extern void func_127598(Out *a, Vec3 *b, Vec3 *c);
extern void func_126078(Vec3 *a, Out *b, float f0, float f1, float f2);

static __inline__ void CopyV(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ Rec *FindRec(Ctx *ctx, unsigned int magic)
{
    unsigned int i;
    
    for (i = 0; i < ctx->count; i++) {
        if (ctx->recs[i].magic == magic)
            return &ctx->recs[i];
    }
    return 0;
}

void func_056F10(void)
{
    Rec *found;
    Out *buf;
    Out *o;
    Item *it;
    Item *end;
    Vec3 tmp;

    D_001F482C[0] = 0;
    found = FindRec(D_00206D90, 0x4D4E4415);
    if (found == 0)
        return;
    buf = (Out *)func_10F7A0(found->n * 0x34, 0, D_0020E858, 0x17A);
    o = buf;
    it = found->items;
    end = it + found->n;
    for (; it != end; it++) {
        Q *q = it->q2->q;
        if (q == 0)
            continue;
        if (func_056DE8(&tmp, (Q2 *)q, 0, 0.015625f) == 0)
            continue;
        func_127598(o, &o->p1, &tmp);
        CopyV(&o->c, &tmp);
        o->d = *q->vec;
        func_126078(&o->d, o, 0.0f, D_0020E928.y, D_0020E928.z);
        o->item = it;
        o++;
    }
    D_001F4830 = buf;
    D_001F482C[0] = o - buf;
}
