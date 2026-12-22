/* RAC5 role
 * Symbol: func_1AED40
 * Name: UpdateActorSwapDelay
 * Kind: descriptive
 * Subsystem: Objects / Actor swap
 * Confidence: medium
 * Behavior: Sets a screen overlay value and counts down a frame timer. When
 *   it runs out, the state becomes 2 and a second timer starts. The one of the
 *   two linked actors that is currently controlled hands over to the other:
 *   the other actor first receives a stored matrix, then the switch routine
 *   runs. A point five units behind the old actor is stored and moved to the
 *   first obstacle on the way.
 * Evidence: D_0024CBEC is the controlled actor compared by several level
 *   routines, func_070C18 and func_070D90 are the two actor switch routines,
 *   func_1208D0 builds a segment from two points and func_021E18 casts it and
 *   returns the hit fraction. The two actors and the use of the point are not
 *   named.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AED40; one complete USA placement
 */

/* LEVEL_02.REL:0x1AED40 */
typedef struct M64 { float f[16]; } M64;
typedef struct Nd { char pad0[0x20]; float dir[3]; char pad2c[4]; float pos[3]; } Nd;
typedef struct Dd {
    Nd *a; Nd *b; char pad8[8]; float v10[3]; char pad1c[4]; M64 *m20; M64 *m24;
} Dd;
typedef struct Obj {
    char pad0[0x45]; unsigned char b45; char pad46[0xE]; Dd *d; char pad58[0x18]; float f70;
} Obj;

extern Nd *D_0024CBEC;
extern void func_0AC910(int a, unsigned int b, int c, int d, int e, int f);
extern void func_070C18(Nd *n, Nd *other);
extern void func_070D90(Nd *n, Nd *other);
extern void func_1208D0(float *p, float *q, float *out);
extern int func_021E18(float *a, float *b, float *c);

static inline void vmad(float *o, float *p, float *v, float k)
{
    o[0] = p[0] + v[0] * k;
    o[1] = p[1] + v[1] * k;
    o[2] = p[2] + v[2] * k;
}

void func_1AED40(Obj *o)
{
    Dd *d;
    Nd *n;
    Nd *other;
    float s[12], t[4];

    func_0AC910(0, 0xFF000000, 0x1E, 0x20, 3, 0);
    o->f70 -= 1.0f;
    if (o->f70 <= 0.0f) {
        o->b45 = 2;
        o->f70 = 12.0f;
        d = o->d;
        n = 0;
        if (D_0024CBEC == d->a) {
            n = d->a;
            other = d->b;
            if (d->m20)
                *(M64 *)other = *d->m20;
            func_070C18(n, other);
        } else if (D_0024CBEC == d->b) {
            n = d->b;
            other = d->a;
            if (d->m20)
                *(M64 *)other = *d->m24;
            func_070D90(n, other);
        }
        vmad(d->v10, n->pos, n->dir, -5.0f);
        func_1208D0(n->pos, d->v10, s);
        s[1] += 0.5f;
        s[4] += 0.5f;
        if (func_021E18(s, t, 0)) {
            vmad(d->v10, s, s + 6, t[0]);
            d->v10[1] -= 0.5f;
        }
    }
}
