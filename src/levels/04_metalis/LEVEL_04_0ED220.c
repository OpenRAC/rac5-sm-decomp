/* RAC5 role
 * Symbol: func_0ED220
 * Name: UpdateAnchorBeforeTarget
 * Kind: descriptive
 * Subsystem: Camera / Target anchor
 * Confidence: medium
 * Behavior: Does nothing for a null target. Takes the position of the active
 *   camera record, or of a default record when there is none, and the vector
 *   from it to the target, raised by the model row offset when the model has
 *   one. Shortens that vector by the radius of the owner and stores camera
 *   position plus vector as the anchor point of the owner.
 * Evidence: func_000FE0 returns the active record when it is enabled,
 *   otherwise D_00231740 is used. That these are camera records is inferred
 *   from the other camera functions that share the active record; the use of
 *   the anchor is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0ED220; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0ED220 */
typedef struct Row {
    char pad[0x28];
    float off;
    char pad2[0x34 - 0x2C];
} Row;

typedef struct Model {
    char pad0[4];
    Row *rows;
    char pad1[0x3C - 8];
    unsigned char hasOff;
} Model;

typedef struct Tgt {
    char pad0[0x30];
    float pos[3];
    char pad1[4];
    Model *model;
    unsigned char idx;
} Tgt;

typedef struct Ref {
    char pad[0x30];
    float pos[3];
} Ref;

typedef struct Sub {
    char pad0[0x20];
    float radius;
} Sub;

typedef struct Self {
    char pad0[0xC];
    float anchor[3];
    char pad1[0x24 - 0x18];
    Sub sub;
} Self;

extern Ref D_00231740;
extern float sqrtf(float x);
extern char *func_000FE0(void);

static __inline__ void Sub3(float *d, const float *a, const float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void Add3(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ void Scale3(float *d, float m)
{
    d[0] *= m;
    d[1] *= m;
    d[2] *= m;
}

static __inline__ float LengthSquared(const float *d)
{
    return d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
}

void func_0ED220(Self *self, Tgt *t)
{
    Ref *r;
    float d[3];
    float p[3];
    float excess;
    Sub *sub;

    if (t == 0)
        return;
    sub = &self->sub;
    if (func_000FE0())
        r = (Ref *)func_000FE0();
    else
        r = &D_00231740;
    Sub3(d, t->pos, r->pos);
    if (t->model->hasOff)
        d[1] += t->model->rows[t->idx].off;
    excess = sqrtf(LengthSquared(d)) - sub->radius;
    if (!(LengthSquared(d) < 2.3841858e-07f))
        Scale3(d, excess / sqrtf(LengthSquared(d)));
    Add3(p, r->pos, d);
    self->anchor[0] = p[0];
    self->anchor[1] = p[1];
    self->anchor[2] = p[2];
}
