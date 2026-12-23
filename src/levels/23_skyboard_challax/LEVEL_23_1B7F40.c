/* RAC5 role
 * Symbol: func_1B7F40
 * Name: EmitWaveSurfaceParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Emits the wanted number of particles on a height grid that
 *   belongs to an object. Every particle is set up from the settings, placed
 *   at a random angle and radius, lifted to the height of the nearest grid
 *   point and transformed by the object matrix. Its velocity keeps its length
 *   and is turned to the up axis of the object, blended with a random
 *   direction by the spread value.
 * Evidence: func_08CFE0 is the PAR_Emit body of this module and returns room
 *   for 0x40-byte records, func_1B7398 fills a record with random settings and
 *   func_116C90 multiplies a point by a 4x3 matrix. The grid cell is taken
 *   from 0x30-byte points with a height at 0x24; the object that owns the grid
 *   is not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1B7F40; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1B7F40 */
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float floorf(float value);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix43 {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Matrix43;

typedef struct GridPoint {
    char pad00[0x24];
    float height;
    char pad28[0x8];
} GridPoint;

typedef struct ParticleSettings ParticleSettings;

typedef struct Source {
    GridPoint *points;
    int side;
    Matrix43 *matrix;
    float radius_min;
    float radius_max;
    float base_height;
    float spread;
    ParticleSettings *settings;
} Source;

typedef struct Particle {
    Vec3 position;
    Vec3 velocity;
    char pad18[0x28];
} Particle;

extern void func_1B7398(Particle *particle, ParticleSettings *settings);
extern void func_116C90(Vec3 *out, Matrix43 *matrix, Vec3 *in);
extern Particle *func_08CFE0(int *count, int emitter, int wanted);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    return Sqrt(Dot(v, v));
}

static __inline__ void Scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Normalize(Vec3 *out, Vec3 *v)
{
    float k = Length(v);

    k = 1.0f / k;
    Scale(out, v, k);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = z;
    angle = (float)rand() * 2.9258361598e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = SinFromCos(angle, cosine);
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void Mix(Vec3 *out, Vec3 *a, Vec3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ unsigned char GridIndex(Source *source, unsigned char x, unsigned char z)
{
    int stride = source->side * 4;

    return x * 2 + (z & 1) + (z >> 1) * stride;
}

void func_1B7F40(int emitter, Source *source, int wanted)
{
    while (wanted > 0) {
        int count;
        Particle *list = func_08CFE0(&count, emitter, wanted);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = list + count;
        for (particle = list; particle != end; particle++) {
            Vec3 direction;
            Vec3 local;
            float angle;
            float radius;
            float cosine;
            float sine;
            float speed;
            unsigned char column;
            unsigned char row;

            func_1B7398(particle, source->settings);
            angle = RandRange(-3.1415927f, 3.1415927f);
            radius = RandRange(source->radius_min, source->radius_max);
            cosine = cosf(angle);
            sine = SinFromCos(angle, cosine);
            local.x = sine * radius;
            local.z = cosine * radius;
            column = (int)floorf((float)(source->side - 1) * (local.x * 0.5f + 0.5f) + 0.5f);
            row = (int)floorf((float)(source->side - 1) * (local.z * 0.5f + 0.5f) + 0.5f);
            local.y = source->points[GridIndex(source, column, row)].height - source->base_height;
            func_116C90(&particle->position, source->matrix, &local);
            Normalize(&direction, &source->matrix->up);
            if (source->spread > 0.0f) {
                Vec3 random;

                RandomDirection(&random);
                Mix(&direction, &direction, &random, source->spread);
            }
            speed = sqrtf(particle->velocity.x * particle->velocity.x + particle->velocity.y * particle->velocity.y + particle->velocity.z * particle->velocity.z);
            Scale(&particle->velocity, &direction, speed);
        }
        wanted -= count;
    }
}
