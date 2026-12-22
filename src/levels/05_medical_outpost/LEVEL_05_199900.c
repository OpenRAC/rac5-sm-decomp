/* RAC5 role
 * Symbol: func_199900
 * Name: SweepProbeAndDamage
 * Kind: descriptive
 * Subsystem: Combat / Contact damage
 * Confidence: medium
 * Behavior: Sweeps from a point half a unit ahead of the object against the
 *   collision shapes of the object at D_002213F0, using a sweep value of 1.75.
 *   On contact it applies damage at the object's position, taken from a table
 *   by round and by a two-way selector. If there is no contact, and a status
 *   bit is clear, it repeats the test against the target returned by
 *   func_019918 and uses that target's own damage method. When the damage call
 *   returns 4 it also runs the object's break-up step. It returns 1 on contact
 *   and 0 otherwise.
 * Evidence: The shape list comes from each object's class table by part
 *   number. The table row is D_002096F0 minus 1. That func_039890 is the
 *   damage call and D_002213F0 the player is inferred from their use in other
 *   accepted sources; the meaning of result 4 is still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x199900; one complete USA placement
 */

/* LEVEL_05.REL:0x199900 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int type;
    float s[9];
} Shape;

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x10];
    ShapeList *list;
    char pad14[0x20];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Class;

typedef struct {
    float dir[4];
    char pad10[0x20];
    float pos[4];
    Class *cls;
    unsigned char part;
} Obj;

typedef struct {
    unsigned int low;
    int high;
} Pair;

typedef struct {
    char pad00[0x20];
    float damage[1][4][4];
} DamageTable;

extern Obj *D_002213F0;
extern Vec4 D_00212C10;
extern DamageTable D_00208D00;
extern int D_002096F0;

extern int func_01F338(float *out, Vec4 *b, Vec4 *c, Vec4 *d, Shape *items, int n, Obj *v, float x);
extern int func_0270A8(void);
extern int func_039890(float duration, int effect, int mode, const float *position, const Vec4 *axis, Obj *object);
extern Pair func_039920(void);
extern Obj *func_019918(void);
extern int func_019A48(int a, int b, float *pos, Vec4 *c, Obj *d, float unused, float dy);
extern void func_199188(Obj *o);

static __inline__ int Sweep(float *out, Vec4 *b, Vec4 *c, Vec4 *d, Obj *t, float x)
{
    ShapeList *l = t->cls->parts[t->part].list;

    return func_01F338(out, b, c, d, l->shapes, l->count, t, x);
}

static __inline__ float Damage(int col)
{
    return D_00208D00.damage[D_002096F0 - 1][func_0270A8()][col];
}

static __inline__ void AddScaled3(Vec4 *d, const float *a, const float *b, float k)
{
    d->x = a[0] + b[0] * k;
    d->y = a[1] + b[1] * k;
    d->z = a[2] + b[2] * k;
}

static __inline__ void Negate3(Vec4 *d, const float *a)
{
    d->x = -a[0];
    d->y = -a[1];
    d->z = -a[2];
}

int func_199900(Obj *o)
{
    Vec4 p;
    Vec4 q;
    Vec4 a;
    float frac;
    Obj *t;

    AddScaled3(&p, o->pos, o->dir, 0.5f);
    q = D_00212C10;
    Negate3(&q, o->dir);
    if ((unsigned char)Sweep(&frac, &a, &p, &q, D_002213F0, 1.75f)) {
        if (func_039890(Damage(2), 1, 2, o->pos, &q, o) == 4)
            func_199188(o);
        return 1;
    }
    if ((func_039920().low & 0x400) == 0) {
        t = func_019918();
        if (t != 0 && t->cls->parts != 0) {
            if ((unsigned char)Sweep(&frac, &a, &p, &q, t, 1.75f)) {
                if (func_019A48(1, 2, o->pos, &q, o, Damage(2), 0.0f) == 4)
                    func_199188(o);
                return 1;
            }
        }
    }
    return 0;
}
