/* RAC5 role
 * Symbol: func_1C6E30
 * Name: DrawSurvivalBotGlow
 * Kind: inferred
 * Subsystem: Enemies / Survival bot
 * Confidence: medium
 * Behavior: Draws one green sprite behind the object. The value at the start
 *   of its extra record, limited to 0 to 9, picks a strip of the texture that
 *   is one tenth wide; the strip is mirrored when a save bit is set.
 * Evidence: func_0A0978 queues a sprite that faces the camera with a size, a
 *   color and two texture corners. func_029E98 tests a bit of the global
 *   flags. The sprite lies 0.75 units behind the object along its forward
 *   axis. What the digit strip shows is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C6E30; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C6E30 */
typedef struct B12 {
    float x;
    float y;
    float z;
} B12;

typedef struct Ext {
    char pad_00[0x18];
    float amount;
} Ext;

typedef struct Obj {
    char pad_00[0x10];
    float dir[3];
    char pad_1C[0x14];
    float pos[3];
    char pad_3C[0x1C];
    Ext *ext;
} Obj;

extern unsigned int D_002225EC;

extern int func_029E98(unsigned int bit);
extern void func_0A0978(B12 *, float, float, unsigned int, int, int, float, float, float, float);

static __inline__ float *Clamp(float *v, float *lo, float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ void Mad3(float *out, float *a, float *b, float k)
{
    out[0] = a[0] + b[0] * k;
    out[1] = a[1] + b[1] * k;
    out[2] = a[2] + b[2] * k;
}

void func_1C6E30(Obj *o)
{
    B12 p;
    float lo;
    float hi;
    float a;
    float b;
    float t;

    lo = 0.0f;
    hi = 9.0f;
    a = *Clamp(&o->ext->amount, &lo, &hi) * 0.10000000149011612f;
    b = a + 0.10000000149011612f;
    if (func_029E98(4)) {
        t = a;
        a = b;
        b = t;
    }
    Mad3(&p.x, o->pos, o->dir, -0.75f);
    func_0A0978(&p, 0.5f, 0.5f, D_002225EC, 0xFF40FF00, 0, a, b, 0.0f, 1.0f);
}
