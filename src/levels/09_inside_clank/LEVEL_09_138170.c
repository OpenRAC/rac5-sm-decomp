/* RAC5 role
 * Symbol: func_138170
 * Name: StartHitEffect
 * Kind: descriptive
 * Subsystem: Projectile / Effects
 * Confidence: high
 * Behavior: Starts the end phase of a projectile when it hits something. It
 *   emits one flash particle at the position and resets the state and the life
 *   value. When the hit surface is a movable object with an orthonormal
 *   matrix, the position and the targets are moved into its space. For every
 *   target it then records the target, builds a side axis towards the
 *   projectile and a spin axis, sets the anchor point, fills two groups of
 *   random spin samples, and adds the first point of the trail.
 * Evidence: The step function of the projectile calls it with the
 *   projectile, the target list and the hit record after a sweep. func_093ED8
 *   is PAR_Emit, func_11F898 inverts a rigid matrix, func_11B888 fills polar
 *   samples and func_0EA618 adds a trail point. The per-frame update of the
 *   projectile ages the same life value and spins the samples of the same
 *   records.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x138170; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x138170 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Class {
    char pad_00[0x3C];
    unsigned int flags;
} Class;

typedef struct Owner {
    char pad_00[0x10];
    Class *cls;
} Owner;

typedef struct Row {
    Vec3 v;
    float w;
} Row;

typedef struct Matrix {
    Row right;
    Row up;
    Row forward;
    Row pos;
} Matrix;

typedef struct Node {
    Matrix matrix;
    Owner *owner;
} Node;

typedef struct Frame {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Frame;

typedef struct Particle {
    float life;
    Vec3 pos;
    char *style;
} Particle;

typedef struct Spark {
    Matrix *target;
    Vec3 axis;
    Vec3 anchor;
    Vec3 side;
    Vec4 spin_a[4];
    Vec4 spin_b[4];
} Spark;

typedef struct Part {
    char pad_00[0x28];
    unsigned int count;
    float time;
    Node *surface;
    Spark sparks[1];
} Part;

typedef struct Projectile {
    char pad_00[0x30];
    Vec3 pos;
    float w;
    char pad_40[5];
    unsigned char state;
    char pad_46[0x12];
    Part *part;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float life;
} Projectile;

typedef struct Hit {
    char pad_00[0x10];
    Node *node;
    int kind;
} Hit;

typedef struct Emitters {
    int hit;
} Emitters;

typedef struct TrailPoint {
    Vec3 pos;
    Vec3 up;
    float width;
    float time;
} TrailPoint;

typedef struct Trail {
    char pad_00[0x1C];
    Matrix *space;
} Trail;

extern Emitters D_001F0C28;
extern char D_001F0C30[];
extern Matrix D_002019C0;
extern const float D_00205498[4];
extern const float D_002054A8[4];
extern Trail D_00378F70[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern Particle *func_093ED8(int *count, int emitter, int requested);
extern void func_11F898(Matrix *out, Matrix *in, int flag);
extern void func_11F1C8(Vec4 *out, Matrix *m, Vec4 *v);
extern void func_11E410(Matrix *out, Matrix *a, Matrix *b);
extern void func_120CD0(Vec3 *u, Vec3 *v, Vec3 *n);
extern void func_11B888(Vec4 *out, int count, float angle_low, float angle_high, float distance_low,
                        float distance_high);
extern void func_0EA618(Trail *trail, TrailPoint *point, int flag);

static inline long IsUnit(const Vec3 *v)
{
    unsigned char unit = fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 1e-05f;

    return unit;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline unsigned char Normalize(Vec3 *d, const Vec3 *s)
{
    float length = s->x * s->x + s->y * s->y + s->z * s->z;
    float k;

    if (length < 2.3841858e-07f)
        return 0;
    k = 1.0f / sqrtf(length);
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
    return 1;
}

static inline void NormalizeSelf(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (length < 2.3841858e-07f)
        return;
    k = 1.0f / sqrtf(length);
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static inline void Invert(Matrix *out, Matrix *in)
{
    func_11F898(out, in, 0);
    out->right.w = 0.0f;
    out->up.w = 0.0f;
    out->forward.w = 0.0f;
    out->pos.w = 1.0f;
}

static inline void MakeFrame(Frame *frame, const Vec3 *up)
{
    func_120CD0(&frame->right, &frame->forward, (Vec3 *)up);
    Copy(&frame->up, up);
}

static inline void EmitFlash(int emitter, const Vec3 *pos, char *style)
{
    int count;
    Particle *p = func_093ED8(&count, emitter, 1);

    if (count != 0) {
        p->life = 1.0f;
        p->pos = *pos;
        p->style = style;
    }
}

void func_138170(Projectile *o, Matrix **targets, Hit *hit)
{
    Matrix inverse;
    TrailPoint point;
    Vec3 delta;
    Frame frame;
    Part *part = o->part;
    Matrix *space;
    unsigned int i;

    o->flags |= 0x20;
    EmitFlash(D_001F0C28.hit, &o->pos, D_001F0C30);
    o->state = 1;
    o->life = 1.0f;
    space = 0;
    if (hit->kind == 2 && (hit->node->owner->cls->flags & 8) && IsUnit(&hit->node->matrix.right.v)
        && IsUnit(&hit->node->matrix.up.v) && IsUnit(&hit->node->matrix.forward.v)) {
        part->surface = hit->node;
        space = &hit->node->matrix;
        Invert(&inverse, space);
        func_11F1C8((Vec4 *)&o->pos, &inverse, (Vec4 *)&o->pos);
    } else {
        part->surface = 0;
    }
    point.width = 1.0f;
    Copy(&point.pos, &o->pos);
    part->time = 0.0f;
    for (i = 0; i < part->count; i++) {
        Matrix *target = targets[i];
        Spark *spark = &part->sparks[i];
        Vec3 *up;

        if (part->surface != 0) {
            func_11E410(target, target, &inverse);
            D_00378F70[i].space = space;
        } else {
            D_00378F70[i].space = &D_002019C0;
        }
        spark->target = target;
        up = &point.up;
        Copy(up, &target->up.v);
        Sub(&delta, &o->pos, &target->pos.v);
        if (Normalize(&spark->side, &delta)) {
            Cross(&spark->axis, &spark->side, up);
            NormalizeSelf(&spark->axis);
        } else {
            MakeFrame(&frame, up);
            Copy(&spark->side, &frame.right);
            Copy(&spark->axis, &frame.forward);
        }
        Scale(&delta, &spark->side, 0.5f);
        Add(&spark->anchor, &target->pos.v, &delta);
        func_11B888(spark->spin_a, 4, D_00205498[0], D_00205498[1], D_00205498[2], D_00205498[3]);
        func_11B888(spark->spin_b, 4, D_002054A8[0], D_002054A8[1], D_002054A8[2], D_002054A8[3]);
        func_0EA618(&D_00378F70[i], &point, 1);
    }
}
