/* RAC5 role
 * Symbol: func_1AF958
 * Name: FireRyno
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Sets a 20-tick timer, scales the owner's direction for the weapon variant
 *   and starts animation three. Spends one use, sets a flag if any remain and triggers
 *   a viewer effect for the alternate variant.
 * Evidence: The Ryno update selects item 15 through func_0242A8 and func_024B20. The
 *   variant indexes D_0023FA28 and gates func_0E19E0.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1B0DD8
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 dir;
    char pad_2C[0xCC];
    int link;
} Owner;

typedef struct {
    Owner *owner;
    int state;
    char pad_08[0x118];
    unsigned char flag;
} Extra;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0x12];
    Extra *extra;
    char pad_5C[0x14];
    float timer;
} Actor;

typedef struct {
    char pad_00[0x40];
    int uses;
} Entry;

typedef struct {
    char pad_00[0xD];
    unsigned char gauge;
} Gauge;

extern float D_0023FA28[];
extern int D_00234170;
extern Gauge D_0024B730;

extern Entry *func_0242A8(int a, int b);
extern int func_024B20(int a, int b);
extern void func_012290(float *v);
extern void func_0E19E0(int a, int b, unsigned int c, int d, int e, int f, unsigned int g, float f0, float f1, float f2);
extern void func_080188(Actor *a, int b, int c, int d, float f0, float f1);

static __inline__ void Scale3(float *out, float *in, float k)
{
    out[0] = k * in[0];
    out[1] = k * in[1];
    out[2] = k * in[2];
}

void func_1AF958(Actor *a)
{
    Extra *x;
    Owner *o;
    Entry *e;
    int idx;
    float v[3];
    float s;

    x = a->extra;
    o = x->owner;
    e = func_0242A8(0xF, o->link);
    idx = func_024B20(0xF, o->link);
    a->timer = 20.0f;
    s = D_0023FA28[idx];
    Scale3(v, &o->dir.x, s);
    func_012290(v);
    if (idx != 0) {
        func_0E19E0(0, 0, 0xFFFFFFFFu, 0, 7, 0, 0xFFFFFFFFu, 5.0f, 0.0f, 0.75f);
    }
    x->state = 3;
    func_080188(a, 3, 0, 1, 0.10000000149011612f, 0.0f);
    a->mode = 8;
    e->uses = e->uses - 1;
    if (e->uses != 0) {
        x->flag = 1;
    }
    if (D_00234170 == 7) {
        if ((unsigned int)(D_0024B730.gauge - 1) < 0x3F) {
            D_0024B730.gauge = 0x80;
        }
    }
}
