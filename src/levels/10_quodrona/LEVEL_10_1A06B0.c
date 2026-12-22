/* RAC5 role
 * Symbol: func_1A06B0
 * Name: InitTracerRecord
 * Kind: descriptive
 * Subsystem: Effects / Tracer
 * Confidence: medium
 * Behavior: Fills the object's auxiliary record from a target point: the
 *   target position raised by 2, two copies of start positions, a unit
 *   direction extended by 10 units and a lead point from twice the velocity.
 *   It sets two timers to 30, stores the given argument and requests a looping
 *   sound when none is attached yet.
 * Evidence: The target comes from D_0023EADC and the call to func_081000
 *   passes four floats of the record at D_00211814 and the handle address.
 *   What the object represents in the game is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A06B0; one complete USA placement
 */

/* LEVEL_10.REL:0x1A06B0 */
typedef struct { float x, y, z; } V3;
typedef struct { char pad[0x30]; V3 pos; } Tgt;
typedef struct {
    char pad0[0x28];
    V3 p;
    char pad1[0x5C - 0x34];
    V3 q;
    V3 u;
    V3 r;
    V3 d;
    float f8C;
    int f90;
    int f94;
} Aux;
typedef struct {
    char pad0[0x20];
    V3 vel;
    float padv;
    V3 pos;
    char pad1[0x45 - 0x3C];
    unsigned char flag;
    char pad2[0x58 - 0x46];
    Aux *aux;
    char pad3[0x70 - 0x5C];
    float f70;
} Obj;
typedef struct { char pad[0x14]; float a, b, c, d; } Info;

extern Tgt *D_0023EADC;
extern Info *D_00211814;
extern float sqrtf(float x);
extern void func_081000(Obj *o, int sound, int *handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);

static inline void Copy(V3 *dst, V3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Sub(V3 *d, V3 *a, V3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Normalize(V3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(len < 2.3841858e-7f)) {
        inv = 1.0f / sqrtf(len);
        v->x = v->x * inv;
        v->y = v->y * inv;
        v->z = v->z * inv;
    }
}

static inline void MulAdd(V3 *d, V3 *a, V3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

void func_1A06B0(Obj *o, int arg)
{
    Aux *e = o->aux;

    Copy(&e->p, &D_0023EADC->pos);
    e->p.y += 2.0f;
    Copy(&e->q, &o->pos);
    Copy(&e->r, &e->p);
    Sub(&e->d, &e->p, &o->pos);
    Normalize(&e->d);
    MulAdd(&e->d, &e->p, &e->d, 10.0f);
    MulAdd(&e->u, &e->q, &o->vel, 2.0f);
    o->f70 = 30.0f;
    e->f8C = 30.0f;
    o->flag = 1;
    e->f90 = arg;
    if (o != 0 && D_00211814 != 0 && e->f94 == 0) {
        func_081000(o, (int)D_00211814, &e->f94, 0, 0, 0, 0, 1,
                    D_00211814->a, D_00211814->b, D_00211814->c, D_00211814->d);
    }
}
