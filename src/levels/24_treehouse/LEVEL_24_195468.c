/* RAC5 role
 * Symbol: func_195468
 * Name: EmitSideParticles
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: medium
 * Behavior: Queues two particles, one 1.15 units to each side of the object
 *   along its right axis, both at the same height raised by 0.5. Their size
 *   runs between a tenth of the object's counter, limited to 9, and that value
 *   plus 0.1. The two sizes are swapped when bit 4 of a global mask is set.
 * Evidence: func_096020 packs a position, colour and size pairs into a
 *   particle record. func_027930 tests one bit of a global word. The offset
 *   along the axis vector is multiplied by zero, so it has no effect. The
 *   meaning of the counter is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x195468; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x195468 */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct Cnt {
    unsigned int pad0;
    unsigned int n;
} Cnt;

typedef struct Obj {
    V3 right;
    float pad0C[5];
    V3 axis;
    float pad2C;
    V3 pos;
    char pad3C[0x54 - 0x3C];
    Cnt *cnt;
} Obj;

extern unsigned int D_001D9D64;

extern int func_027930(unsigned int bit);
extern void func_096020(V3 *pos, float p0, float p1, unsigned int flags, int a, float s0, float s1, float s2, float s3, int b);

static __inline__ unsigned int *MinP(unsigned int *a, unsigned int *b)
{
    return (*a <= *b) ? a : b;
}

static __inline__ unsigned int *MaxP(unsigned int *a, unsigned int *b)
{
    return (*a < *b) ? b : a;
}

static __inline__ void AddScaled(V3 *d, V3 *a, V3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ unsigned int Clamp(unsigned int *v, unsigned int lo, unsigned int hi)
{
    return *MinP(MaxP(v, &lo), &hi);
}

void func_195468(Obj *o)
{
    V3 a;
    V3 b;
    float v;
    float w;
    float t;

    v = (float)Clamp(&o->cnt->n, 0, 9) * 0.1f;
    w = v + 0.1f;
    if (func_027930(4) != 0) {
        t = v;
        v = w;
        w = t;
    }
    AddScaled(&a, &o->pos, &o->right, 1.15f);
    AddScaled(&b, &o->pos, &o->right, -1.15f);
    AddScaled(&a, &a, &o->axis, 0.0f);
    AddScaled(&b, &b, &o->axis, 0.0f);
    a.y = b.y = b.y + 0.5f;
    func_096020(&a, 0.5f, 0.5f, D_001D9D64, 0xFF0000FF, v, w, 0.0f, 1.0f, 0);
    func_096020(&b, 0.5f, 0.5f, D_001D9D64, 0xFF0000FF, v, w, 0.0f, 1.0f, 0);
}
