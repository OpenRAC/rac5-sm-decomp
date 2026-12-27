/* RAC5 role
 * Symbol: func_1F46A8
 * Name: InitSparkAlongLine
 * Kind: descriptive
 * Subsystem: Effects / Sparks
 * Confidence: high
 * Behavior: Fills a spark record for a source object and a target object.
 *   The horizontal direction from target to source is normalised, or replaced
 *   by a default direction when both share the same x and z, and is then
 *   turned into the space of the source's matrix. The speed term is one over a
 *   random value from 22 to 30, and three angles get random values of 12.5 to
 *   17.5, 12 to 18 and 48 to 72 degrees.
 * Evidence: The angle ranges are the radian constants converted to degrees;
 *   the default direction is D_00231818 and the matrix step is func_132A18
 *   followed by func_131D80. One extra field is set to 1 when the target's
 *   table key is 0x6253A65; what that key names is still unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1F5B70
 */

/* LEVEL_04.REL:0x1F5B70 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Mat;

typedef struct {
    float f_00;
    float f_04;
} Vec;

typedef struct {
    float f_00;
    float f_04;
    float f_08;
} Out;

typedef struct {
    char pad_00[0x24];
    int key;
} Tbl;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Tbl *tbl;
} Actor;

typedef struct {
    float f00;
    int w04;
    float f08;
    float f0C;
    float f10;
    int w14;
    float f18;
    float f1C;
    float f20;
    float f24;
} Spark;

extern Vec3 D_00231818;
extern int rand(void);
extern float sqrtf(float x);
extern void func_132A18(Mat *m, Actor *a, int b);
extern void func_131D80(Out *o, Mat *m, Vec *v);

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return (float)rand() * 4.656613e-10f * range + lo;
}

static __inline__ void Normalize2(Vec *v, const Vec3 *def)
{
    float len2 = v->f_00 * v->f_00 + v->f_04 * v->f_04;

    if (len2 < 2.3841858e-7f) {
        v->f_00 = def->x;
        v->f_04 = def->z;
    } else {
        float inv = 1.0f / sqrtf(len2);

        v->f_00 = inv * v->f_00;
        v->f_04 = inv * v->f_04;
    }
}

void func_1F46A8(Spark *s, Actor *src, Actor *dst)
{
    Vec d;
    Mat m;
    Out o;

    if (dst != 0) {
        d.f_00 = src->pos.x - dst->pos.x;
        d.f_04 = src->pos.z - dst->pos.z;
        Normalize2(&d, &D_00231818);
        func_132A18(&m, src, 0);
        func_131D80(&o, &m, &d);
        s->f00 = o.f_08;
        s->w04 = 0;
        s->f08 = -o.f_00;
        s->f0C = 1.0f;
        s->f24 = 1.0f / RandRange(18.0f, 25.0f);
        s->f18 = RandRange(0.21816616f, 0.30543265f);
        s->f1C = RandRange((0.20943953f * STEP), (0.31415927f * 30.0f / 25.0f));
        s->f20 = RandRange((0.83775812f * STEP), (1.2566371f * 30.0f / 25.0f));
        s->w14 = 0;
        if (dst->tbl->key == 0x6253A65)
            s->f10 = 1.0f;
    }
}
