/* RAC5 role
 * Symbol: func_141BA0
 * Name: EmitSurfaceSparks
 * Kind: descriptive
 * Subsystem: Skyboard / Particles
 * Confidence: high
 * Behavior: Emits particles for a speed surface of the skyboard races. The
 *   number that is asked for is taken in parts from one of two particle pools,
 *   chosen by the flag of the surface that marks a slowing one. Each particle
 *   gets a random place along the surface, a side offset of 0.30 to 0.42 with
 *   a random sign, a random direction with a length up to 0.8, a life of 75 to
 *   100 frames plus up to 25, a random width and length, a phase below 17 and
 *   four corner colors mixed at random between two color sets, orange for a
 *   boost and blue for a slowing surface.
 * Evidence: Called by the update of the speed surface LEVEL_22:0x117F90 with
 *   the surface and the count 6. func_08CFE0 is PAR_Emit and returns the first
 *   record and the count of a part. State fields 0xC8 (number of parts of the
 *   strip) and 0x10C (slow flag) are the ones of the accepted caller. The
 *   pools are the words at D_00363918 and D_0036391C behind the surface
 *   textures.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x142E30
 */

/* LEVEL_23.REL:0x142E30 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct SurfaceState {
    char pad00[0xC8];
    unsigned int count;
    char padCC[0x40];
    unsigned char slow;
} SurfaceState;

typedef struct SpeedSurface {
    char pad00[0x58];
    SurfaceState *state;
} SpeedSurface;

typedef struct Spark {
    Vec3 offset;
    float place;
    float side;
    SurfaceState *state;
    float life;
    float time_left;
    float width;
    float length;
    unsigned int colors[4];
    int phase;
    int pad3C;
} Spark;

extern int D_00363918;
extern int D_0036391C;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Spark *func_08CFE0(int *got, int pool, int count);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * Random01();
}

static __inline__ int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static __inline__ float RandomSpan(float span)
{
    return span * Random01();
}

static __inline__ float RandomStep(float low, float high, int steps)
{
    float range = high - low;

    return low + range * (float)(rand() % steps);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.6566123e-10f;
}

static __inline__ float RandomSigned(float low, float high)
{
    return (low + RandomSpan(high - low)) * RandomStep(-1.0f, 1.0f, 2);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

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

static __inline__ void SetLength(Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return;
    scale = length / Sqrt(squared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return t * (b - a) + a;
}

static __inline__ unsigned int MixColor(const unsigned int from, const unsigned int to, float t)
{
    float s = 1.0f - t;
    int blue = (int)(s * (float)(from & 0xFF) + t * (float)(to & 0xFF));
    int green = (int)(s * (float)(from >> 8 & 0xFF) + t * (float)(to >> 8 & 0xFF));
    int red = (int)(s * (float)(from >> 16 & 0xFF) + t * (float)(to >> 16 & 0xFF));
    int alpha = (int)(s * (float)(from >> 24) + t * (float)(to >> 24));

    return alpha << 24 | red << 16 | green << 8 | blue;
}

void func_141BA0(SpeedSurface *surface, int count)
{
    int got;
    int pool;
    SurfaceState *state;

    if (count <= 0 || surface == 0)
        return;
    state = surface->state;
    pool = state->slow ? D_00363918 : D_0036391C;
    while (count > 0) {
        Spark *first = func_08CFE0(&got, pool, count);
        Spark *spark;
        Spark *end;

        if (got == 0)
            break;
        end = first + got;
        for (spark = first; spark != end; spark++) {
            float t;

            spark->place = RandomFloat(0.0f, (float)state->count - 0.01f);
            spark->side = RandomSigned((0.25f * STEP), 0.42f);
            RandomDirection(&spark->offset);
            SetLength(&spark->offset, RandomFloat(0.0f, 0.8f));
            spark->state = state;
            spark->time_left = RandomFloat(75.0f, 100.0f);
            spark->life = spark->time_left + RandomFloat(0.0f, 25.0f);
            t = RandomUnit();
            spark->width = Lerp(0.1f, 0.3f, t);
            spark->length = Lerp(1.5f, 2.0f, t);
            spark->phase = RandomInt(0, 17);
            t = RandomUnit();
            if (!state->slow) {
                spark->colors[2] = MixColor(0x55FF8040, 0x55D0A440, t);
                spark->colors[3] = MixColor(0x45C46030, 0x45947030, t);
                spark->colors[0] = MixColor(0x31FF8000, 0x31D0A400, t);
                spark->colors[1] = MixColor(0x25C46000, 0x25947000, t);
            } else {
                spark->colors[2] = MixColor(0x550040C8, 0x550060A4, t);
                spark->colors[3] = MixColor(0x450010C8, 0x450020A4, t);
                spark->colors[0] = MixColor(0x310020FF, 0x310040E0, t);
                spark->colors[1] = MixColor(0x250000FF, 0x250010E0, t);
            }
        }
        count -= got;
    }
}
