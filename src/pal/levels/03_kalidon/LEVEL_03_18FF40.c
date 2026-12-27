/* RAC5 role
 * Symbol: func_18FF40
 * Name: Lvl3Plant::update
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl3Plant
 * Confidence: high
 * Behavior: Adds the sway rate to the phase of the plant. While the phase is
 *   at most 1 it turns the matrix of the plant by a tenth of the sine of the
 *   phase around a fixed axis and stores the result in the target matrix;
 *   every 64th frame it also picks a random point near one of two fixed
 *   offsets, moves it to world space and spawns one particle there with
 *   randomized sizes, speed and life. When the phase passes 1 it returns to 0
 *   and the rate becomes 1/25 divided by a random number between 5 and 6.
 *   Returns nothing.
 * Evidence: The class table names this slot Lvl3Plant::update. func_1223D0
 *   builds a rotation from an axis and an angle, func_123BD8 multiplies two
 *   matrices, func_124060 transforms a point, and D_0020C638 is the frame
 *   counter tested with 0x3F. The meaning of each float passed to func_0E8F98
 *   is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x191420
 */

/* LEVEL_03.REL:0x191420 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float right[4];
    float up[4];
    float forward[4];
} Basis;

typedef struct {
    Basis basis;
    float pos[4];
} Matrix;

typedef struct {
    Matrix *target;
    char pad04[4];
    float rate;
} Setup;

typedef struct {
    Matrix m;
    char pad40[0x14];
    Setup *setup;
    char pad58[0x18];
    float phase;
} Obj;

extern unsigned int D_0020C638;
extern Vec3 D_00230DA8;
extern Vec3 D_00230D88;
extern Vec3 D_00230D98;
extern Vec3 D_0023D820[2];

extern void func_1223D0(Basis *out, Vec3 *axis, float angle);
extern void func_123BD8(Matrix *out, Matrix *a, Basis *b);
extern void func_124060(Vec3 *out, Matrix *m, Vec3 *v);
extern void func_0E8F98(void *owner, Vec3 *point, Vec3 *a, Vec3 *b, unsigned int color, unsigned int color2, int kind, int count, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float Random(float min, float max)
{
    float range = max - min;

    return Random01() * range + min;
}

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float c;
    float s;
    float radius;

    out->z = (float)rand() * 9.3132257e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

void func_18FF40(Obj *o)
{
    Setup *setup;
    Basis turn;
    Vec3 point;
    float angle;
    float f0;
    float f2;
    float f3;
    float f4;
    float f6;
    float f7;

    setup = o->setup;
    o->phase += setup->rate;
    if (o->phase <= 1.0f) {
        angle = sinf(o->phase * 6.2831855f) * 0.1f;
        func_1223D0(&turn, &D_00230DA8, angle);
        func_123BD8(setup->target, &o->m, &turn);
        if ((D_0020C638 & 0x3F) == 0) {
            RandomDirection(&point);
            Scale(&point, Random(-0.5f, 0.5f));
            Add(&point, &point, &D_0023D820[RandomIndex(2)]);
            func_124060(&point, &o->m, &point);
            f0 = Random(-0.01f, 0.01f) + 0.036f;
            f2 = Random(-0.1f, 0.1f) + 0.2f;
            f3 = Random(-0.1f, 0.1f) + 0.4f;
            f4 = Random(-1.0f, 1.0f) + 10.0f;
            f6 = Random(-0.005f, 0.005f) + 0.015f;
            f7 = Random(-1.0f, 1.0f) + 12.566371f;
            func_0E8F98(0, &point, &D_00230D88, &D_00230D98, 0xFF00BEB0, 0xBEB0, 7, 1, f0, 0.048f, f2, f3, f4, (STEP * STEP), f6, f7);
        }
    } else {
        o->phase = 0.0f;
        setup->rate = (1.0f / 25.0f) / Random(5.0f, 6.0f);
    }
}
