/* RAC5 role
 * Symbol: func_031758
 * Name: StepMoverTowardTarget
 * Kind: descriptive
 * Subsystem: Movement / Steering
 * Confidence: medium
 * Behavior: If the mover has a blocking list and the target position is
 *   accepted by it, runs a push step from that position with the mover
 *   coordinates temporarily replaced, and returns 0. Otherwise it takes the
 *   horizontal direction from the target to the mover, limits the step to 0.2,
 *   tests the stepped point against the mover's region, updates the output
 *   direction when needed and returns 1 when the target is clear or a second
 *   test accepts it, else 0.
 * Evidence: The region test is func_032418 and the second test func_031128;
 *   func_013860 writes the output vector. The exact meaning of the three
 *   region results is inferred from the branches.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x031758; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x031758 */
typedef struct Mv {
    float x;
    float z;
    char pad8[0x10];
    char *blk;
} Mv;
typedef struct Tg {
    char pad0[0x30];
    float pos[4];
} Tg;

extern float sqrtf(float x);
extern int func_1DB600(char *context, char *argument);
extern void func_030820(float amount, char *out, char *actor, float *other, unsigned int flags);
extern int func_032418(unsigned char *o, float *v);
extern void func_013860(void *h, float *vx, float *vz, float *target, float *k);
extern int func_031128(unsigned char *o, float *v, int check, float f);

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ float *MinRef(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float NormXZ(float *v)
{
    float d2 = v[0] * v[0] + v[2] * v[2];
    float one = 1.0f;
    float len;

    if (d2 < 2.38418579e-07f)
        return 0.0f;
    len = sqrtf(d2);
    d2 = one / len;
    v[0] = d2 * v[0];
    v[2] = d2 * v[2];
    return len;
}

static __inline__ void Set3(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

static __inline__ void SubXZ(float *d, Mv *m, float *p)
{
    d[0] = m->x - p[0];
    d[2] = m->z - p[2];
}

int func_031758(float unused, Mv *m, Tg *t, float *out)
{
    float v[4];
    float sv[2];
    float tgt[3];
    float p4[4];
    float len;
    float *tp;
    float step;
    float a;
    float b;
    int r;

    if (m->blk) {
        Copy4(v, t->pos);
        if (func_1DB600(m->blk, (char *)v)) {
            sv[0] = m->x;
            sv[1] = m->z;
            m->x = v[0];
            m->z = v[2];
            func_030820(0.2f, (char *)m, (char *)t, out, 0);
            m->x = sv[0];
            m->z = sv[1];
            return 0;
        }
    }
    SubXZ(v, m, t->pos);
    tp = t->pos;
    len = NormXZ(v);
    p4[0] = m->x;
    p4[2] = m->z;
    p4[1] = t->pos[1];
    p4[3] = 1.0f;
    a = len;
    v[1] = 0;
    b = 0.2f;
    step = *MinRef(&a, &b);
    Set3(tgt, t->pos[0] + v[0] * step, tp[1] + step * v[1], tp[2] + v[2] * step);
    r = func_032418((unsigned char *)m, tgt);
    if (r == 0) {
        func_013860(t, (float *)((char *)m + 8), (float *)((char *)m + 0xC), v, out + 3);
        return 1;
    }
    if (r == 2 && func_031128((unsigned char *)m, p4, 0, 0.75f)) {
        return 1;
    }
    func_013860(t, (float *)((char *)m + 8), (float *)((char *)m + 0xC), v, out + 3);
    return 0;
}
