/* USA LEVEL_06:02ED90, 420-byte candidate; measured 11 December 2026.
 * Profile gnu-ee-trial-divpad, assembler ps2eeas; options: default. Compiled
 * 416 bytes, 41 of 105 words; first difference +0x38. No matching credit.
 * Remaining issue: scheduling across stack stores. Retail never moves loads
 * through the actor pointer above earlier stores to the stack vectors (the
 * four-word position copy and the third direction component); GCC treats the
 * two bases as independent and hoists them. -fno-schedule-insns restores the
 * copy but breaks the mask hoisting and argument reuse, so the first pass did
 * run in retail. The square root and the 1.0 constant also swap registers.
 * Reopen with a source form in which the actor pointer may alias the stack
 * vectors, or a measured scheduler difference.
 */
extern float sqrtf(float x);

typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

typedef struct {
    char pad00[8];
    float f08;
    float f0C;
} Motion;

typedef struct {
    char pad00[0x30];
    float pos[4];
} Actor;

typedef struct {
    float x, y, z, w;
} Vec4;

static __inline__ void Norm2(float *v)
{
    float len;


    len = v[0] * v[0] + v[2] * v[2];
    if (len < 2.3841858e-07f) {
        return;
    }
    len = 1.0f / sqrtf(len);
    v[0] = len * v[0];
    v[2] = len * v[2];
}

extern float *func_018B60(void);
extern int func_02E438(Motion *m, Actor *actor, float *other, Bytes_t s,
                       unsigned long flags);
extern void func_0136F0(Actor *actor, float *vx, float *vz, float *target, float *k);

int func_02ED90(Motion *m, Actor *actor, float *other, Bytes_t s, unsigned long flags)
{
    Vec4 saved;
    Bytes_t t;
    float dir[3];
    float *target;
    float *p = actor->pos;
    float dx, dz;
    int r;

    saved.x = p[0];
    saved.y = p[1];
    saved.z = p[2];
    saved.w = p[3];
    t = s;
    r = func_02E438(m, actor, other, t, flags);
    if (r == 0) {
        target = func_018B60();
        dir[0] = target[0] - actor->pos[0];
        dir[1] = 0.0f;
        dir[2] = target[2] - p[2];
        Norm2(dir);
        func_0136F0(actor, &m->f08, &m->f0C, dir, other + 3);
        return 0;
    }
    if (r != 2)
        return 0;
    dx = saved.x - actor->pos[0];
    dz = saved.z - actor->pos[2];
    return dx * dx + dz * dz <= 0.09f;
}
