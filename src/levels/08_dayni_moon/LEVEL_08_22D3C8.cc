/* RAC5 role
 * Symbol: func_22D3C8
 * Name: EmitCapBurst
 * Kind: descriptive
 * Subsystem: Particles / Cap burst
 * Confidence: high
 * Behavior: Emits a number of particles from a spherical cap around the
 *   third axis of a burst. Each particle gets a random direction inside the
 *   cap, a start distance and a speed along it, two random plane axes for its
 *   quad, and a random start value, life, size, spin and turn from the ranges
 *   of the settings. The particle block is asked for again until all are made
 *   or no room is left.
 * Evidence: The callers LEVEL_08:0x1C3208 and LEVEL_08:0x1C9868 pass a burst
 *   with three axes, a position at 0x24, a cap cosine, two distances and a
 *   settings pointer at 0x3C. PAR_Emit gives the particle records of 0x54
 *   bytes. The two side vectors at 0x18 and 0x24 are cross products with the
 *   world up vector D_00261B08.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x22D3C8; one complete USA placement
 */

/* LEVEL_08.REL:0x22D3C8 */
typedef struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
} Vec3;

typedef struct {
    float m[9];
} Matrix3;

typedef struct {
    float start_min;
    float start_max;
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float drag;
    float size_min;
    float size_max;
    float tilt;
    float spin_min;
    float spin_max;
    float turn_min;
    float turn_max;
} Settings;

typedef struct {
    Matrix3 matrix;
    Vec3 position;
    float cap;
    float radius_min;
    float radius_max;
    Settings *settings;
} Burst;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    Vec3 up;
    Vec3 side;
    float life;
    float start;
    float drag;
    float size;
    Vec2 spin;
    Vec2 turn;
    unsigned char state;
} Particle;

extern "C" {
extern const Vec3 D_00261B08;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern void func_136E98(Vec3 *out, const Matrix3 *matrix, const Vec3 *in);
extern Particle *func_09F6E8(int *count, void *emitter, int wanted);
extern void func_22D3C8(void *emitter, Burst *burst, int wanted, float start, float step);
}

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

#define SIN_COS(angle, sine, cosine)                  \
    {                                                 \
        cosine = cosf(angle);                         \
        sine = Sqrt(1.0f - cosine * cosine);          \
        if (angle < 0.0f) {                           \
            sine = -sine;                             \
        }                                             \
    }

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.3841858e-07f)
        return;
    square = Sqrt(square);
    k = 1.0f / square;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

void func_22D3C8(void *emitter, Burst *burst, int wanted, float start, float step)
{
    Settings *settings = burst->settings;
    float radius_min = burst->radius_min;
    float radius_range = (burst->radius_max - radius_min) * 4.656613e-10f;
    float start_min = settings->start_min;
    float start_range = (settings->start_max - start_min) * 4.656613e-10f;
    float life_min = settings->life_min;
    float life_range = (settings->life_max - life_min) * 4.656613e-10f;
    float speed_min = settings->speed_min;
    float speed_range = (settings->speed_max - speed_min) * 4.656613e-10f;
    float cap_min = burst->cap;
    float cap_range = (1.0f - cap_min) * 4.656613e-10f;
    float size_min = settings->size_min;
    float size_range = (settings->size_max - size_min) * 4.656613e-10f;
    float drag = settings->drag;
    float tilt_min = -settings->tilt;
    float tilt_range = (settings->tilt + settings->tilt) * 4.656613e-10f;
    float spin_min = settings->spin_min;
    float spin_range = (settings->spin_max - spin_min) * 4.656613e-10f;
    float turn_min = settings->turn_min;
    float turn_range = (settings->turn_max - turn_min) * 4.656613e-10f;
    float center_x = burst->position.x;
    float center_y = burst->position.y;
    float center_z = burst->position.z;
    float seed = rand();

    while (wanted > 0) {
        int count;
        Particle *list = func_09F6E8(&count, emitter, wanted);
        Particle *particle;
        Particle *end;

        if (count == 0) {
            break;
        }
        end = list + count;
        for (particle = list; particle != end; particle++) {
            float radius_seed = NextSeed(seed);
            float radius = radius_min + radius_range * radius_seed;
            float start_seed = NextSeed(radius_seed);
            float first = start_min + start_range * start_seed;
            float life_seed = NextSeed(start_seed);
            float life = life_min + life_range * life_seed;
            float speed_seed = NextSeed(life_seed);
            float speed = speed_min + speed_range * speed_seed;
            float cap_seed = NextSeed(speed_seed);
            float height = cap_min + cap_range * cap_seed;
            float around_seed = NextSeed(cap_seed);
            float around = around_seed * 2.9258362e-09f + -3.1415927f;
            float size_seed = NextSeed(around_seed);
            float size = size_min + size_range * size_seed;
            float tilt_seed = NextSeed(size_seed);
            float tilt = tilt_min + tilt_range * tilt_seed;
            float axis_seed = NextSeed(tilt_seed);
            float axis_angle = axis_seed * 2.9258362e-09f + -3.1415927f;
            float spin_angle_seed = NextSeed(axis_seed);
            float spin_angle = spin_angle_seed * 2.9258362e-09f + -3.1415927f;
            float spin_seed = NextSeed(spin_angle_seed);
            float spin = spin_min + spin_range * spin_seed;
            float turn;
            float cosine;
            float sine;
            float position_x, position_y, position_z;
            float velocity_x, velocity_y, velocity_z;
            Vec2 *spin_vector;

            seed = NextSeed(spin_seed);
            turn = turn_min + turn_range * seed;
            SIN_COS(around, sine, cosine);

            float ring = Sqrt(1.0f - height * height);
            Vec3 local;
            Vec3 middle;
            Vec3 direction = { { { cosine * ring, sine * ring, height } } };

            middle = direction;
            local = middle;
            func_136E98(&direction, &burst->matrix, &local);
            SIN_COS(axis_angle, sine, cosine);

            float width = Sqrt(1.0f - tilt * tilt);
            Vec3 axis;
            Vec3 copy;
            Vec3 tilted = { { { cosine * width, tilt, sine * width } } };

            copy = tilted;
            axis = copy;
            Cross(&particle->side, &D_00261B08, &axis);
            Normalize(&particle->side);
            Cross(&particle->up, &axis, &particle->side);
            position_x = center_x + direction.x * radius;
            position_y = center_y + direction.y * radius;
            position_z = center_z + direction.z * radius;
            velocity_x = direction.x * speed;
            velocity_y = direction.y * speed;
            velocity_z = direction.z * speed;
            particle->position.x = position_x;
            particle->position.y = position_y;
            particle->position.z = position_z;
            particle->velocity.x = velocity_x;
            particle->velocity.y = velocity_y;
            particle->velocity.z = velocity_z;
            particle->life = life;
            particle->start = first;
            particle->size = size;
            particle->drag = drag;
            spin_vector = &particle->spin;
            SIN_COS(spin_angle, sine, cosine);

            float turn_cosine = cosf(turn);
            float turn_sine = Sqrt(1.0f - turn_cosine * turn_cosine);

            if (turn < 0.0f) {
                turn_sine = -turn_sine;
            }
            particle->turn.y = turn_sine;
            particle->turn.x = turn_cosine;
            spin_vector->x = cosine * spin;
            spin_vector->y = sine * spin;
            particle->state = 0;
        }
        wanted -= count;
    }
}
