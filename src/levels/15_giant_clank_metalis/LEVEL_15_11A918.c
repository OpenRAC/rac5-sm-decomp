/* RAC5 role
 * Symbol: func_11A918
 * Name: EmitLitSphereParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles in batches as large as
 *   the stream grants. Each one starts at a random distance in a random
 *   direction around the center of the emitter and moves outward; size, life
 *   and speed are drawn from the ranges of the particle type. Its light value
 *   comes from the angle between the direction and a fixed axis, limited to 0
 *   to 1 and scaled by a random shade. A random value also picks one of 64
 *   combinations of four texture corners, packed in one word from the width
 *   and height of the texture. The last two arguments, the time of the first
 *   emission and the interval, are not read.
 * Evidence: func_07B5A8 hands out runs of 56-byte records and their count,
 *   func_07B840 and func_07D2E8 give the texture word of the stream and its
 *   width and height, and the constants 16807, 127773 and 2836 are those of a
 *   common random number step. The effect that uses the emitter is not named
 *   by this code.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11A918; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x11A918 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float size_min;
    float size_max;
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float base;
    float ambient;
    float shade;
    float diffuse;
    unsigned int color;
    Vec3 axis;
} ParticleType;

typedef struct {
    Vec3 position;
    float radius_min;
    float radius_max;
    ParticleType *type;
    int tag;
} Emitter;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int color;
    float light;
    float rest;
    unsigned int corners;
    int tag;
} Particle;

typedef struct {
    unsigned int first;
    unsigned int second;
    int tail[0];
} Pair;

typedef struct {
    Pair at[8];
} PairTable;

extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *granted, int stream, int count);
extern int func_07B840(int stream);
extern void func_07D2E8(int *width, int *height, int texture);

static inline float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline float Dot(float ax, float ay, float az, float bx, float by, float bz)
{
    return ax * bx + ay * by + az * bz;
}

static inline float TwiceMin(float a, float b)
{
    float gap = fabsf(b - a);

    return a + b - gap;
}

static inline float TwiceMax(float a, float b)
{
    float gap = fabsf(b - a);

    return a + b + gap;
}

static inline float Saturate(float x)
{
    return TwiceMin(TwiceMax(x, 0.0f), 2.0f) * 0.25f;
}

void func_11A918(int stream, Emitter *emitter, int count, float age, float interval)
{
    ParticleType *type = emitter->type;
    int tag = emitter->tag;
    float radius_min = emitter->radius_min;
    float radius_scale = (emitter->radius_max - emitter->radius_min) * 4.656612873077393e-10f;
    float size_min = type->size_min;
    float size_scale = (type->size_max - type->size_min) * 4.656612873077393e-10f;
    float life_min = type->life_min;
    float life_scale = (type->life_max - type->life_min) * 4.656612873077393e-10f;
    float speed_min = type->speed_min;
    float speed_scale = (type->speed_max - type->speed_min) * 4.656612873077393e-10f;
    float shade_scale = (0.0f - type->shade) * 4.656612873077393e-10f;
    float x = emitter->position.x;
    float y = emitter->position.y;
    float z = emitter->position.z;
    float axis_x = type->axis.x;
    float axis_y = type->axis.y;
    float axis_z = type->axis.z;
    unsigned int color = type->color;
    float base = type->base;
    float ambient = type->ambient;
    float diffuse = type->diffuse;
    int width;
    int height;

    func_07D2E8(&width, &height, ((unsigned int)func_07B840(stream) >> 16) & 0x7FF);
    {
        unsigned int right = width;
        unsigned int bottom = height << 16;
        unsigned int mid_x = right >> 1;
        unsigned int mid_y = bottom >> 1;
        PairTable first;
        PairTable first_corners = {{
            {0, mid_x | mid_y},
            {mid_y, mid_x},
            {mid_x, mid_y},
            {mid_x | mid_y, 0},
            {mid_x, right | mid_y},
            {mid_x | mid_y, right},
            {right, mid_x | mid_y},
            {right | mid_y, mid_x}
        }};

        first = first_corners;
        {
            PairTable last;
            PairTable last_corners = {{
                {mid_y, mid_x | bottom},
                {bottom, mid_x | mid_y},
                {mid_x | mid_y, bottom},
                {mid_x | bottom, mid_y},
                {mid_x | mid_y, right | bottom},
                {mid_x | bottom, right | mid_y},
                {right | mid_y, mid_x | bottom},
                {right | bottom, mid_x | mid_y}
            }};
            float seed;
            int granted;

            last = last_corners;
            seed = (float)rand();
            while (count > 0) {
                Particle *list = func_07B5A8(&granted, stream, count);
                Particle *particle;
                Particle *end;

                if (granted == 0)
                    break;
                end = list + granted;
                for (particle = list; particle != end; particle++) {
                    float radius, size, life, speed, shade, angle, cosine, sine, radial;
                    float dx, dy, dz;
                    float light;
                    float r1, r2, r3, r4, r5, r6, r7;
                    int corner;
                    Pair *low;
                    Pair *high;

                    radius = radius_min + radius_scale * seed;
                    r1 = NextRandom(seed);
                    size = size_min + size_scale * r1;
                    r2 = NextRandom(r1);
                    life = life_min + life_scale * r2;
                    r3 = NextRandom(r2);
                    speed = speed_min + speed_scale * r3;
                    r4 = NextRandom(r3);
                    shade = shade_scale * r4 + 1.0f;
                    r5 = NextRandom(r4);
                    dz = r5 * 9.313225746154785e-10f + -1.0f;
                    r6 = NextRandom(r5);
                    angle = r6 * 2.925836239953128e-09f + -3.1415927410125732f;
                    r7 = NextRandom(r6);
                    corner = (int)(r7 * 2.9802322387695312e-08f) & 0x3F;
                    seed = r7;
                    cosine = cosf(angle);
                    sine = SineFromCosine(angle, cosine);
                    radial = Sqrt(1.0f - dz * dz);
                    dx = cosine * radial;
                    dy = sine * radial;
                    light = Saturate((ambient + diffuse * -Dot(axis_x, axis_y, axis_z, dx, dy, dz)) * shade) * 255.89999389648438f;
                    particle->light = light;
                    particle->rest = base * 255.89999389648438f * shade - light;
                    particle->age = 0.0f;
                    particle->rate = 1.0f / life;
                    Set(&particle->position, x + dx * radius, y + dy * radius, z + dz * radius);
                    Set(&particle->velocity, dx * speed, dy * speed, dz * speed);
                    particle->size = size;
                    particle->color = color;
                    particle->tag = tag;
                    low = &first.at[corner & 7];
                    high = &last.at[corner >> 3];
                    particle->corners = low->first | (low->second << 2) | (high->first << 4) | (high->second << 6);
                }
                count -= granted;
            }
        }
    }
}
