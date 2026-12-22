/* RAC5 role
 * Symbol: func_0557C8
 * Name: BuildGrindRailTable
 * Kind: descriptive
 * Subsystem: Moby / Grind rail
 * Confidence: high
 * Behavior: Finds the object class record with key 0x4D4E4415 in the level
 *   data and allocates one 52-byte entry per instance. For every instance that
 *   has a path, and whose first direction can be computed, it builds an
 *   orthonormal frame along the path, stores the first path point shifted by a
 *   constant offset in that frame, and links the instance. It stores the table
 *   in D_001FD830 and the number of entries in D_001FD82C.
 * Evidence: The key belongs to GrindrailController in the class callback
 *   table. func_0556A0 returns the first path direction, func_1253F0 is the
 *   accepted look-at helper that builds two perpendicular vectors, func_123F68
 *   transforms the offset D_002178A8, and func_10D9B8 is the level allocator.
 *   The type of the instance records is partly inferred.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0557C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0557C8 */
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

extern Ctx *D_0020F9F0;
extern int D_001FD82C[1];
extern Out *D_001FD830;
extern char D_002177D8[];
extern const Vec3 D_002178A8;

extern void *func_10D9B8(int size, int a, char *file, int line);
extern int func_0556A0(Vec3 *out, Q2 *src, int a, float f);
extern void func_1253F0(Out *a, Vec3 *b, Vec3 *c);
extern void func_123F68(Vec3 *a, Out *b, float f0, float f1, float f2);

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

void func_0557C8(void)
{
    Rec *found;
    Out *buf;
    Out *o;
    Item *it;
    Item *end;
    Vec3 tmp;

    D_001FD82C[0] = 0;
    found = FindRec(D_0020F9F0, 0x4D4E4415);
    if (found == 0)
        return;
    buf = (Out *)func_10D9B8(found->n * 0x34, 0, D_002177D8, 0x17A);
    o = buf;
    it = found->items;
    end = it + found->n;
    for (; it != end; it++) {
        Q *q = it->q2->q;
        if (q == 0)
            continue;
        if (func_0556A0(&tmp, (Q2 *)q, 0, 0.015625f) == 0)
            continue;
        func_1253F0(o, &o->p1, &tmp);
        CopyV(&o->c, &tmp);
        o->d = *q->vec;
        func_123F68(&o->d, o, 0.0f, D_002178A8.y, D_002178A8.z);
        o->item = it;
        o++;
    }
    D_001FD830 = buf;
    D_001FD82C[0] = o - buf;
}
