/* USA LEVEL_01:1CEC70, 480-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 476
 * bytes, 31 of 120 words; first difference +0x1C. No matching credit.
 * Remaining issue: saved registers. Retail keeps the body position pointer
 * in a saved register across the sweep call and assigns the output, mover
 * and body pointers to other saved registers; naming the pointer in a local
 * lets GCC drop the doubled origin stores.
 * Reopen with a pointer form that keeps those stores, or caller evidence
 * for the body type.
 */
typedef struct {
    float normal[3];
    union { unsigned char b; unsigned short h; unsigned int w; } s;
    const void *object;
    int hit_kind;
} Contact;

typedef struct {
    char pad0[0xC];
    float vel[3];
    char pad18[0x40 - 0x18];
    int mode;
} Mover;

typedef struct {
    char pad0[0x30];
    float pos[3];
} Body;

extern int func_020CE0(float distance, float *output, Contact *contact,
                       const float *origin, const float *direction,
                       unsigned int filter_mask, unsigned int filter_value,
                       unsigned int reject_flags);
extern void func_1CE2F0(Mover *first, Body *second, const float *vector);
extern const float D_00217E88[];

typedef struct {
    int kind;
    const void *object;
} HitOut;

static __inline__ void Add(float *d, const float *p, const float *q)
{
    d[0] = p[0] + q[0];
    d[1] = p[1] + q[1];
    d[2] = p[2] + q[2];
}

static __inline__ void MulAdd(float *d, const float *p, const float *v, float s)
{
    d[0] = p[0] + v[0] * s;
    d[1] = p[1] + v[1] * s;
    d[2] = p[2] + v[2] * s;
}

static __inline__ void Neg(float *d, const float *s)
{
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
}

static __inline__ int IsPassable(const Contact *c)
{
    return !(c->s.b & 1);
}

int func_1CEC70(Mover *a, Body *b, const float *offset, int unused, HitOut *out)
{
    float origin[4];
    float dir[4];
    Contact c;
    float t;

    Add(origin, b->pos, offset);
    MulAdd(origin, origin, a->vel, 0.3f);
    Neg(dir, a->vel);

    if (func_020CE0(0.6f, &t, &c, origin, dir, 0x838, 0, 0)
        && IsPassable(&c)) {
        const float *v;
        if (c.s.h & 4) {
            a->mode = 1;
            v = c.normal;
        } else if (c.normal[1] >= 0.7f) {
            a->mode = 0;
            v = D_00217E88;
        } else {
            goto fail;
        }
        func_1CE2F0(a, b, v);
        MulAdd(b->pos, origin, dir, t);
        if (out) {
            out->kind = c.hit_kind;
            out->object = c.object;
        }
        return 1;
    }
fail:
    if (out)
        out->kind = 0;
    return 0;
}
