/* RAC5 role
 * Symbol: func_1832D0
 * Name: SpawnDebrisBurst
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Starts twelve particles around a center. Each start point is a
 *   random point within 0.7 of the center, moved a tenth of the given velocity
 *   further. The first four points also start a larger effect of a random size
 *   between 0.3 and 0.6, the first of them always with texture 14. Every
 *   particle is then moved by the full velocity and spawned with a small pull
 *   against the vector D_00206D08, a random or fixed texture and a delay that
 *   grows by one second for each group of four. The first argument is not
 *   read.
 * Evidence: rand, cosf and sqrtf build the random direction; func_183258
 *   starts the larger effect with a texture number and a size, and func_0DF548
 *   receives the point, the pull vector, a color and the delay in frames. The
 *   textures come from the six-entry table D_00211C08. What the burst shows in
 *   the game is not known.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x184788
 */

/* LEVEL_06.REL:0x184788 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec3 D_00206D08;
extern int D_00211C08[6];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_183258(Vec4 *position, Vec3 *velocity, int texture, float size);
extern void func_0DF548(int blend, void *position, Vec3 *acceleration, float size, float growth, float width,
                        float height, float spin, float f5, unsigned int color, float f6, int kind, int texture,
                        float delay, int d, int e, int f, unsigned int tint);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int RandMod(int n)
{
    return rand() % n;
}

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ void RandomDirection(Vec4 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Add(Vec4 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ Vec3 *ScaleTo(Vec3 *out, const Vec3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}

static __inline__ int RandomTexture(void)
{
    return D_00211C08[RandMod(6)];
}

static __inline__ void Spawn(Vec4 *position, Vec3 *acceleration, int texture, float delay, unsigned int tint)
{
    func_0DF548(2, position, acceleration, 0.0010000000474974513f, (0.0010000000474974513f * STEP * STEP), 50.0f, 37.0f, (0.10000000894069672f * STEP),
                (0.3f * (1.0f / 25.0f)), 0xFFFFFFCC, 0.0f, 1, texture, delay, 1, 1, 0, tint);
}

static __inline__ void StartPuff(Vec4 *position, Vec3 *velocity, int texture, float size)
{
    func_183258(position, velocity, texture, size);
}

void func_1832D0(void *source, Vec3 *center, Vec3 *velocity)
{
    Vec4 position;
    Vec3 step;
    Vec3 acceleration;
    float interval = 1.0f;
    float delay = 0.0f;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        int kind;
        Vec3 *pull;

        if ((i & 3) == 0) {
            delay += interval;
        }
        position.w = 1.0f;
        RandomDirection(&position);
        Scale(&position, RandRange(0.0f, 0.7f));
        Add(&position, center);
        ScaleTo(&step, velocity, 0.1f);
        Add(&position, &step);
        if (i < 4) {
            StartPuff(&position, velocity, (i == 0) ? 14 : RandomTexture(), RandRange(0.3f, 0.6f));
        }
        pull = ScaleTo(&acceleration, &D_00206D08, -(0.0010000000474974513f * 30.0f / 25.0f));
        kind = (i & 1) ? 39 : RandomTexture();
        Add(&position, velocity);
        Spawn(&position, pull, kind, (float)(int)(delay * 25.0f), 0xFFFFFFFF);
    }
}
