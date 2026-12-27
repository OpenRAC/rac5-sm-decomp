/* RAC5 role
 * Symbol: func_19E8A8
 * Name: FireRyno
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Sets a 20-tick timer, scales the owner's direction for the weapon variant
 *   and starts animation three. Spends one use, sets a flag if any remain and triggers
 *   a viewer effect for the alternate variant.
 * Evidence: The Ryno update selects item 15 through func_0235C0 and func_023E38. The
 *   variant indexes D_00213558 and gates func_0DA6C8.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x19FD50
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

extern float D_00213558[];
extern int D_002096F0;
extern Gauge D_0021CC30;

extern Entry *func_0235C0(int a, int b);
extern int func_023E38(int a, int b);
extern void func_012478(float *v);
extern void func_0DA6C8(int a, int b, unsigned int c, int d, int e, int f, unsigned int g, float f0, float f1, float f2);
extern void func_07A398(Actor *a, int b, int c, int d, float f0, float f1);

static __inline__ void Scale3(float *out, float *in, float k)
{
    out[0] = k * in[0];
    out[1] = k * in[1];
    out[2] = k * in[2];
}

void func_19E8A8(Actor *a)
{
    Extra *x;
    Owner *o;
    Entry *e;
    int idx;
    float v[3];
    float s;

    x = a->extra;
    o = x->owner;
    e = func_0235C0(0xF, o->link);
    idx = func_023E38(0xF, o->link);
    a->timer = 20.0f;
    s = D_00213558[idx];
    Scale3(v, &o->dir.x, s);
    func_012478(v);
    if (idx != 0) {
        func_0DA6C8(0, 0, 0xFFFFFFFFu, 0, 7, 0, 0xFFFFFFFFu, 5.0f, 0.0f, 0.75f);
    }
    x->state = 3;
    func_07A398(a, 3, 0, 1, 0.10000000149011612f, 0.0f);
    a->mode = 8;
    e->uses = e->uses - 1;
    if (e->uses != 0) {
        x->flag = 1;
    }
    if (D_002096F0 == 7) {
        if ((unsigned int)(D_0021CC30.gauge - 1) < 0x3F) {
            D_0021CC30.gauge = 0x80;
        }
    }
}
