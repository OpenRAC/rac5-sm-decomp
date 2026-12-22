/* RAC5 role
 * Symbol: func_0EEC70
 * Name: InitParticleMotionAndFade
 * Kind: descriptive
 * Subsystem: Particles / Spawn
 * Confidence: high
 * Behavior: Fills the random part of a new particle from its emitter. It
 *   picks an angle in a range and stores its sine and cosine, a random life
 *   time, a second random duration used to compute the per-frame step of each
 *   color channel toward a random target color, and a random end size with the
 *   size step for another random duration.
 * Evidence: LEVEL_01 0x0E89E0 calls it for each particle it has just
 *   created, and func_12CE88 blends the two emitter colors by a random
 *   fraction. The channel steps are the byte differences divided by the
 *   duration; the frame unit of the durations is assumed from the integer
 *   subtraction.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0EEC70; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0EEC70 */
typedef struct Param {
    float f0;
    float f1;
    float f2;
    float f3;
    int i4;
    int i5;
    int i6;
    int i7;
    int pad20;
    unsigned int a24;
    unsigned int a28;
} Param;

typedef struct Sub {
    Param *p;
    int i4;
    float f8;
    float fC;
    int i10;
    unsigned char d[4];
    float f18;
    float f1c;
} Sub;

typedef struct Obj {
    char pad0[8];
    unsigned char col[4];
    char pad1[12];
    float f18;
    char pad2[8];
    Sub sub;
} Obj;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern unsigned int func_12CE88(unsigned int a, unsigned int b, float t);

static __inline__ float RandUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ int RandMod(int n)
{
    return n ? rand() % n : 0;
}

static __inline__ float RandFloat(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * RandUnit();
}

static __inline__ int RandInt(int lo, int hi)
{
    return lo + RandMod(hi - lo);
}

void func_0EEC70(Obj *o)
{
    Sub *s = &o->sub;
    Param *p = o->sub.p;
    unsigned char *oc;
    unsigned char *c4;
    float a;
    float c;
    float n2;
    float sn;
    unsigned int dur;
    unsigned int cw;

    a = RandFloat(p->f2, p->f3);
    if (rand() & 1)
        a = -a;
    c = cosf(a);
    n2 = 1.0f - c * c;
    sn = sqrtf(n2);
    if (a < 0.0f)
        sn = -sn;
    o->sub.f8 = sn;
    o->sub.fC = c;
    s->i4 = RandInt(p->i4, p->i5);
    dur = RandInt(p->i6, p->i7);
    cw = func_12CE88(p->a24, p->a28, RandUnit()) | ((unsigned int)(RandMod(47) + 80) << 24);
    oc = o->col;
    c4 = (unsigned char *)&cw;
    s->d[0] = (int)(((float)c4[3] - (float)oc[3]) / (float)dur);
    s->d[1] = (int)(((float)c4[2] - (float)oc[2]) / (float)dur);
    s->d[2] = (int)(((float)c4[1] - (float)oc[1]) / (float)dur);
    s->d[3] = (int)(((float)c4[0] - (float)oc[0]) / (float)dur);
    s->i10 = s->i4 - dur;
    s->f18 = RandFloat(p->f0, p->f1);
    s->f1c = (s->f18 - o->f18) / (float)RandInt(p->i6, p->i7);
}
