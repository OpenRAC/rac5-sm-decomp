/* RAC5 role
 * Symbol: func_162830
 * Name: BeginGuidedDirection
 * Kind: inferred
 * Subsystem: Actor state / Aiming
 * Confidence: medium
 * Behavior: Runs only when the object's definition hash is 0x2B1CB65C. It
 *   sets two float parameters and state 5, then sets the direction in the
 *   object's state. With a target it uses the unit vector from the object to
 *   the target and passes it to func_03CCA0; without one it copies a vector
 *   from the owner or its anchor. It then sets the byte at offset 13 of
 *   D_0024B730 to 0x80 when D_00234170 is 7 or 9 and the byte is from 1 to 63.
 * Evidence: func_06C5E8 tests an owner state value, func_03CEA0 returns the
 *   owner's embedded block at offset 0x40, and func_03CCA0 updates the owner's
 *   orientation from a direction. Accepted functions use the same test on
 *   D_00234170 and D_0024B730. The class behind the hash is not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x162830; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x162830 */
extern float sqrtf(float x);

typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Def {
    char pad0[0x24];
    unsigned hash;
} Def;

typedef struct Own {
    char pad0[0x100];
    short mode;
    char pad102[0x49A];
    char *anchor;
} Own;

typedef struct Fx {
    Own *own;
    V3 dir;
    char pad10[4];
    float f14, f18;
} Fx;

typedef struct Obj {
    char pad0[0x30];
    V3 pos;
    char pad3c[4];
    Def *def;
    char pad44;
    unsigned char state;
    char pad46[0x12];
    Fx *fx;
} Obj;

typedef struct Hud {
    char pad[0xD];
    unsigned char flag;
} Hud;

extern int D_00234170;
extern Hud D_0024B730;

extern int func_06C5E8(Own *o);
extern char *func_03CEA0(Own *o);
extern void func_03CCA0(Own *o, V3 *d);

static __inline__ void Sub3(V3 *d, V3 *a, V3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Dot3(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale3(V3 *d, V3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static __inline__ int Normalize(V3 *d, V3 *s)
{
    float l = Dot3(s, s);
    float k;

    if (l < 2.3841858e-07f)
        return 0;
    k = 1.0f / sqrtf(l);
    Scale3(d, s, k);
    return 1;
}

void func_162830(Obj *o, Obj *t)
{
    Fx *fx;
    Own *own;
    V3 d;
    int r;

    if (o->def->hash != 0x2B1CB65C)
        return;
    fx = o->fx;
    own = fx->own;
    r = func_06C5E8(own);
    fx->f14 = 3.0000598f;
    fx->f18 = 0.50000995f;
    o->state = 5;
    if (t) {
        Sub3(&d, &t->pos, &o->pos);
        Normalize(&d, &d);
        Copy3(&fx->dir, &d);
        func_03CCA0(own, &d);
    } else {
        if (!r && own->mode == 0x1F) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 15 of 137 words differ */
                Copy3(&fx->dir, (V3 *)(own->anchor + 0x20));
            } while (0);
        } else {
            Copy3(&fx->dir, (V3 *)(func_03CEA0(own) + 0x20));
        }
    }
    if (D_00234170 == 7 && (unsigned)(D_0024B730.flag - 1) < 0x3F) {
        D_0024B730.flag = 0x80;
    } else if (D_00234170 == 9 && (unsigned)(D_0024B730.flag - 1) < 0x3F) {
        D_0024B730.flag = 0x80;
    }
}
