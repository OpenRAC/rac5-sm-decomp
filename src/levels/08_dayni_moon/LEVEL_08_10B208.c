/* RAC5 role
 * Symbol: func_10B208
 * Name: EmitCircleTrail
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: medium
 * Behavior: Emits the wanted number of particles into a group in blocks,
 *   until the group has no free particle. Each particle gets a random life
 *   between two bounds, a start point and a rate on a circle of the given
 *   radius at a random angle, start and end values for its width and length
 *   with the rate between them, two colors, a random rotation as sine and
 *   cosine, and a pointer to the matrix that it follows. The start speed and
 *   the decay come from the square root of height divided by gravity.
 * Evidence: func_09F6E8 is the emit function of the particle groups and
 *   returns the block and its count. The accepted muzzle glow update at
 *   LEVEL_04:0x1E1530 calls it with the trail settings of a projectile, its
 *   muzzle matrix and a count of 6. The names of the settings follow from
 *   their use and the drawing code was not checked.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x10B208; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x10B208 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float radius;
    float height;
    int life_min;
    int life_max;
    float gravity;
    float angle_min;
    float angle_max;
    int color_start;
    int color_end;
    float width_start_min;
    float width_start_max;
    float length_start_min;
    float length_start_max;
    float width_end_min;
    float width_end_max;
    float length_end_min;
    float length_end_max;
} Trail;

typedef struct {
    float height;
    float x;
    float y;
    Matrix *matrix;
    Vec2 rate;
    float speed;
    float decay;
    float gravity;
    float width;
    float width_rate;
    float length;
    float length_rate;
    float sine;
    float cosine;
    int color_start;
    int color_end;
    int age;
    float age_rate;
} Particle;

extern float cosf(float x);
extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_09F6E8(int *count, char *group, int wanted);

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandomBelow(int count)
{
    if (count != 0)
        return rand() % count;
    return 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ void SetDirection(Vec2 *out, float angle)
{
    out->x = cosf(angle);
    out->y = sinf(angle);
}

static __inline__ void Scale(Vec2 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

void func_10B208(char *group, Trail *trail, Matrix *matrix, int wanted)
{
    float time = sqrtf(trail->height / trail->gravity);
    int count;

    while (wanted > 0) {
        Particle *first_particle = func_09F6E8(&count, group, wanted);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = first_particle + count;
        for (particle = first_particle; particle != end; particle++) {
            float rate = 1.0f / (float)RandomInt(trail->life_min, trail->life_max);
            float first;
            float last;
            float angle;

            particle->speed = -time;
            particle->decay = time * rate;
            particle->gravity = trail->gravity;
            first = RandomRange(trail->width_start_min, trail->width_start_max);
            last = RandomRange(trail->width_end_min, trail->width_end_max);
            particle->width = first;
            particle->width_rate = (last - first) * rate;
            first = RandomRange(trail->length_start_min, trail->length_start_max);
            last = RandomRange(trail->length_end_min, trail->length_end_max);
            particle->length = first;
            particle->length_rate = (last - first) * rate;
            particle->age = 0;
            particle->age_rate = rate;
            particle->color_start = trail->color_start;
            particle->color_end = trail->color_end;
            angle = Random() * 2.0f * 3.1415927f;
            SetDirection(&particle->rate, angle);
            particle->height = -trail->height;
            particle->x = particle->rate.x * -trail->radius;
            particle->y = particle->rate.y * -trail->radius;
            Scale(&particle->rate, rate);
            angle = RandomRange(trail->angle_min, trail->angle_max);
            particle->cosine = cosf(angle);
            particle->sine = sinf(angle);
            particle->matrix = matrix;
        }
        wanted -= count;
    }
}
