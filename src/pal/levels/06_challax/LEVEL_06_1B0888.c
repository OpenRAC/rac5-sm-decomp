/* RAC5 role
 * Symbol: func_1B0888
 * Name: SpawnTrailPuffs
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: medium
 * Behavior: Emits seven sprites at the object's position moved back by two
 *   units along the third row of the current basis and raised by 0.1. Each
 *   sprite gets the same size, color and timing settings and a small random
 *   value between -0.05 and 0.05 that is halved and scaled. Returns nothing.
 * Evidence: func_0011D8 returns the current basis or 0, in which case the
 *   fixed matrix D_00206C40 is used. func_0DF548 is the sprite emitter that
 *   several effects call with a position, the data block D_00206CE8 and a
 *   packed color. The caller at 0x1B0848 runs it when it changes the object's
 *   state. What the random value controls is not established.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1B1D88
 */

/* LEVEL_06.REL:0x1B1D88 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
} Obj;

extern int rand(void);
extern char *func_0011D8(void);
extern char D_00206C40[];
extern char D_00206CE8[];
extern int D_00284B40[];
extern void func_0DF548(int first, Vec4 *pos, char *data, unsigned int color,
                        float f0, float f1, float f2, float f3,
                        float f4, float f5, float f6,
                        int i4, int i5, float f7, int i6, int i7, int i8, unsigned int i9);

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Mad3(Vec4 *d, float *row, float k)
{
    d->x = d->x + row[0] * k;
    d->y = d->y + row[1] * k;
    d->z = d->z + row[2] * k;
}

static __inline__ void Puff(Vec4 *d, float life, unsigned int none, int style)
{
    func_0DF548(0, d, D_00206CE8, 0xFFFFEEAA, 1.0f, (0.0002f * STEP * STEP), 37.0f, 25.0f, life, 0.0f, 1.0f, 1, style, 0.0f, 0, 0, 0, none);
}

static __inline__ float RandRange(float lo, float hi)
{
    float d = hi - lo;

    return (float)rand() * 4.656612873077393e-10f * d + lo;
}

void func_1B0888(Obj *self)
{
    Vec4 d;
    float *p;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        p = (float *)(func_0011D8() != 0 ? func_0011D8() : D_00206C40);
        Copy4(&d, &self->pos);
        Mad3(&d, p + 8, -2.0f);
        d.y = d.y + 0.1f;
        Puff(&d, RandRange(-0.05f, 0.05f) * 0.5f * (1.0f / 25.0f) * 60.0f, 0xFFFFFFFF, D_00284B40[3]);
    }
}
