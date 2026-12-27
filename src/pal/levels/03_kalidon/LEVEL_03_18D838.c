/* RAC5 role
 * Symbol: func_18D838
 * Name: EmitAimedTrails
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Takes the vector from an actor to the target frame, places one
 *   flash particle a quarter of the way along it, then emits fifteen trails
 *   from the actor position whose directions come from random rotations around
 *   the normalized vector.
 * Evidence: func_001200 or the default frame D_00230CC0 gives the target,
 *   func_121FF8 builds a rotation from an axis and a random angle, and
 *   func_0DC028 receives the actor position with the rotated vector. What the
 *   effect belongs to in the game is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x18ED18
 */

/* LEVEL_03.REL:0x18ED18 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    float right[4];
    float up[4];
    float forward[4];
    Vec3 pos;
    float w;
} Frame;

typedef struct {
    Frame frame;
} Actor;

extern Frame D_00230CC0;
extern char D_00230D78[];

extern float sqrtf(float x);
extern int rand(void);
extern Frame *func_001200(void);
extern void func_0E4A30(int first, Vec3 *pos, void *data, unsigned int color, float f0, float f1, float f2, float f3,
                        float f4, float f5, float f6, int fifth, int sixth, float f7, int seventh, int eighth, int ninth,
                        unsigned int tenth);
extern void func_121FF8(Mat4 *m, float x, float y, float z, float angle);
extern void func_1242E8(Vec3 *out, Mat4 *mat, Frame *v);
extern void func_0DC028(int a, Vec3 *pos, Vec3 *dir, float f0, float f1, float f2, unsigned int c0, unsigned int c1,
                        float f3, float f4, int d, float f5, int e, int f);

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void ScaleBy(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Scale(Vec3 *d, float s, Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(sq);
}

static __inline__ void SetLength(Vec3 *d, Vec3 *v, float length)
{
    float s;

    s = length / Length(v);
    Scale(d, s, v);
}

static __inline__ float Random(float max)
{
    return (float)rand() * 4.656613e-10f * max;
}

static __inline__ Frame *GetTarget(void)
{
    if (func_001200() != 0) {
        return func_001200();
    }
    return &D_00230CC0;
}

static __inline__ void EmitFlash(Vec3 *pos)
{
    func_0E4A30(1, pos, D_00230D78, 0xFFA0FFA0, 0.5f, 0.0f, 8.3335f, 6.2501245f, 0.036f, (0.20000002f * STEP), 0.0f,
                3, 0x18, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_18D838(Actor *a)
{
    Vec3 d;
    Vec3 p;
    Vec3 n;
    Mat4 m;
    Vec3 t;
    Frame *target;
    Frame *frame;
    Vec3 *dir;
    unsigned int i;

    target = GetTarget();
    frame = &a->frame;
    dir = &d;
    Sub(dir, &target->pos, &frame->pos);
    ScaleBy(dir, 0.25f);
    Add(&p, &frame->pos, dir);
    SetLength(&n, dir, 1.0f);
    EmitFlash(&p);
    for (i = 0; i < 15; i++) {
        func_121FF8(&m, n.x, n.y, n.z, Random(6.2831855f));
        func_1242E8(&t, &m, target);
        func_0DC028(0, &frame->pos, &t, 0.288f, 1.0f, 0.2f, 0x8040FFA0, 0xA0FFA0, 0.004f, (2.0f * STEP), 0, 1.0f, 3, 0);
    }
}
