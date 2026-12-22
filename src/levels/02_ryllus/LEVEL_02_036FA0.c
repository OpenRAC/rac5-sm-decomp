/* RAC5 role
 * Symbol: func_036FA0
 * Name: AttachToTargetFrame
 * Kind: inferred
 * Subsystem: Actor / Orientation
 * Confidence: medium
 * Behavior: When the target of the object's state carries any of three
 *   flags, clears the target link, stops both linked nodes and returns 0.
 *   Otherwise it stores the object's position and its negation, runs the
 *   attach step, and, if a third argument is given, multiplies the target
 *   matrix by a relative rotation and rebuilds its three axes as an
 *   orthonormal basis; it then returns 1.
 * Evidence: func_12AE30 and func_12B100 are matrix products, and the code
 *   normalizes one axis with sqrtf and takes two cross products. The meaning
 *   of the three flags and of the third argument is inferred from use only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x036FA0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x036FA0 */
typedef struct Tgt {
    float c[3];
    int c0C;
    float w[3];
    int w1C;
    float u[3];
    char pad2c[0x38];
    unsigned int f64;
} Tgt;
typedef struct Node { char pad[0x45]; unsigned char b45; } Node;
typedef struct St {
    Tgt *t;
    Node *n4;
    Node *n8;
    char padC[0x48];
    float a54[3];
    float n60[3];
    char pad6c[0x42];
    unsigned char bAE;
} St;
typedef struct Self { float f[3]; char pad[0x4C]; St *st; } Self;
extern float sqrtf(float);
extern void func_160E60(Node *n, unsigned char kind, int flag);
extern void func_036428(char *record);
extern void func_12AE30(void *out, void *a, void *b);
extern void func_12B100(void *out, void *a, void *b);

static inline void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static inline void Neg3(float *d, float *s)
{
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
}

static inline void Cross3(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static inline void Norm3(float *v)
{
    float d2, inv;
    d2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(d2 < 2.3841858e-07f)) {
        inv = 1.0f / sqrtf(d2);
        v[0] *= inv;
        v[1] *= inv;
        v[2] *= inv;
    }
}

int func_036FA0(Self *self, void *p)
{
    St *st;
    Tgt *t;
    float *u;
    float *w;
    char buf[0x30];
    st = self->st;
    if (st->t->f64 & 0xE) {
        st->t = 0;
        func_160E60(st->n4, st->n4->b45, 1);
        func_160E60(st->n8, st->n8->b45, 1);
        return 0;
    }
    Copy3(st->a54, self->f);
    Neg3(st->n60, self->f);
    func_036428((char *)self);
    self->st->bAE = 1;
    if (p) {
        func_12AE30(buf, self, p);
        t = st->t;
        func_12B100(t, t, buf);
        Norm3(t->u);
        Cross3(t->c, t->w, t->u);
        u = t->u;
        w = t->w;
        t->c0C = 0;
        Norm3(t->c);
        t->w[0] = u[1] * t->c[2] - u[2] * t->c[1];
        w[1] = u[2] * t->c[0] - t->u[0] * t->c[2];
        w[2] = t->u[0] * t->c[1] - u[1] * t->c[0];
        t->w1C = 0;
    }
    return 1;
}
