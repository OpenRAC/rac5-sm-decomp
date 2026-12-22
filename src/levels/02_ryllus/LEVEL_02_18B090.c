/* RAC5 role
 * Symbol: func_18B090
 * Name: StepFollowerAlongPath
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Moves the speed value kept in the follower state toward the
 *   target argument with a damped, limited spring step, run once or twice
 *   depending on the frame time. It then advances the object along its path at
 *   that speed, turns its basis toward the path point, rebuilds its display
 *   flags and links its collision box in the small or large pool, or unlinks
 *   it when no box is available. Returns nothing.
 * Evidence: func_015A20 is the shared step that moves a position towards a
 *   path target, func_0141B0 receives the unit direction to that target, and
 *   func_088610 with func_09BC40 fill and insert the box in one entry of
 *   D_00246BF8 depending on an extent of 8 units, as in other level code.
 *   Which object uses it is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18B090; one complete USA placement
 */

/* LEVEL_02.REL:0x18B090 */
extern float sqrtf(float x);

typedef struct Node Node;
struct Node {
    Node *next;
    char pad4[0xB];
    unsigned char flag;
    int owner;
    Node *prev;
    char pad18[0x18];
    float pos;
    float vel;
};

typedef struct {
    float k0;
    float k1;
    float limit;
} Tune;

typedef struct {
    int w0;
    int w4;
    int w8;
    int wC;
    int w10;
    int w14;
    char pad18[0x1C];
} Slot;

typedef struct {
    char pad0[4];
    Slot *slots;
    char pad8[0x38];
    unsigned char kindBits;
} Shape;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3c[4];
    Shape *shape;
    char pad44[0];
    unsigned char slot;
    char pad45[0x1F];
    unsigned int flags;
} Obj;

typedef struct {
    int w0;
} Cfg;

extern float D_00203F1C;
extern char D_00238738[];
extern char D_0022CE08[];
typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_00246BF8[];
extern int func_015A20(float x, float y, float *p, float *q, int w, float *c, int b, int z);
extern void func_0141B0(void *o, void *a, float *dir, char *t, char *u);
extern int func_088610(float *a, float *b, int c);
extern void func_09BC40(Entry *t, void *st, float *a, float *b, unsigned int flags);

static __inline__ int *MinP(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void Spring(float *pos, float *vel, float target, float k0, float k1, float limit, int steps)
{
    float acc;

    if (steps > 0) {
        do {
            acc = (target - *pos) * k0 - *vel * k1;
            *vel = acc;
            if (limit < acc) {
                *vel = limit;
            } else if (acc < -limit) {
                *vel = -limit;
            }
            steps--;
            *pos = *pos + *vel;
        } while (steps != 0);
    }
}

static __inline__ void Unlink(Node *n)
{
    Node *p = n->prev;

    if (p != 0) {
        p->next = n->next;
        if (n->next != 0) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
    }
}

static __inline__ int isFar(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ int Bounds(float *a, float *b, int c)
{
    return func_088610(a, b, c);
}

void func_18B090(Obj *o, Tune *tune, float target)
{
    Cfg *cfg;
    Node *st;
    float d[4];
    float a[4];
    float b[4];
    float len, k;
    float *p;
    float *q;
    float *c;
    unsigned char kb;
    unsigned int fl, fl2, m, alt;
    int n, two, far, idx;
    Slot *s;
    float *lo;

    two = 2;
    n = (int)(D_00203F1C * 59.998802f);
    st = *(Node **)((char *)o + 0x58);
    cfg = *(Cfg **)((char *)o + 0x54);
    Spring(&((float *)st)[0xC], &((float *)st)[0xD], target, tune->k0, tune->k1, tune->limit, *MinP(&n, &two));
    p = o->pos;
    q = (float *)((char *)st + 0x18);
    c = (float *)((char *)st + 0x40);
    kb = ((unsigned char *)st)[0x41];
    func_015A20(((float *)st)[0xC], 1.2f, p, q, cfg->w0, c, kb, 0);
    d[3] = 1.0f;
    d[0] = q[0] - p[0];
    d[1] = q[1] - p[1];
    d[2] = q[2] - p[2];
    len = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (!(len < 2.384185791015625e-07f)) {
        k = 1.0f / sqrtf(len);
        d[0] *= k;
        d[1] *= k;
        d[2] *= k;
    }
    func_0141B0(o, (char *)st + 0x24, d, D_00238738, D_0022CE08);
    s = &o->shape->slots[o->slot];
    m = o->flags & 0x1420;
    alt = m | 1;
    fl = m | 0x81;
    if (s->wC == 0) {
        fl = alt;
    }
    if (s->w10 != 0) {
        fl |= 0x100;
    }
    if (s->w14 != 0) {
        fl |= 0x200;
    }
    if (*(unsigned char *)((char *)o->shape + 0x3F) == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (Bounds(a, b, ((int *)st)[4])) {
        far = isFar(a, b);
        lo = a;
        idx = far;
        Unlink(st);
        st->flag = far;
        func_09BC40(&D_00246BF8[idx], st, lo, b, fl2);
    } else {
        Unlink(st);
    }
}
