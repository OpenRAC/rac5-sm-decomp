/* RAC5 role
 * Symbol: func_102898
 * Name: EmitCylinderParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Emits a number of particles from the surface of a cylinder. For
 *   every particle it draws two sizes, life, speed, spin, turn angle, stretch,
 *   a place along the profile and an angle from one random seed. A place
 *   beyond the caps lies on the side wall and flies outward, a place on a cap
 *   lies between the axis and the rim and flies along the axis with the sign
 *   of the cap. The record receives the remaining life for its age, the
 *   position, the velocity, the color and the cosine and sine of the turn and
 *   spin angles.
 * Evidence: The constants 16807, 127773 and 2836 are the minimal standard
 *   random generator seeded by rand that the other emitters use, and
 *   func_097AF0 is the allocator of particle records. The emitter holds three
 *   axes, a radius at 0x0C, a half height at 0x1C, the center at 0x2C, an
 *   angle range and the settings record at 0x40.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x102898; one complete USA placement
 */

/* LEVEL_10.REL:0x102898 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float startSizeMin, startSizeMax;
    float endSizeMin, endSizeMax;
    float lifeMin, lifeMax;
    float speedMin, speedMax;
    float drag;
    float spin;
    unsigned int color;
    float stretchMin, stretchMax;
    unsigned char keepStretch;
} Settings;

typedef struct {
    Vec3 right;
    float radius;
    Vec3 up;
    float halfHeight;
    Vec3 forward;
    Vec3 center;
    float angleMin, angleMax;
    Settings *settings;
} Emitter;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float drag;
    float size, sizeRange;
    float turnX, turnY;
    float spinX, spinY;
    float alpha;
    float stretch, stretchY;
} Particle;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern Particle *func_097AF0(int *granted, int system, int count);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Vec3_Copy(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Scale(Vec3 *r, Vec3 *a, float s)
{
    r->x = s * a->x;
    r->y = s * a->y;
    r->z = s * a->z;
}

void func_102898(int system, Emitter *emitter, int wanted, float start, float step)
{
    float cap = emitter->radius + emitter->radius;
    float side = emitter->halfHeight + emitter->halfHeight;
    float along_min = -cap;
    float along_range = (cap + cap + side) * 4.656613e-10f;
    float size0_min = emitter->settings->startSizeMin;
    float size0_range = (emitter->settings->startSizeMax - size0_min) * 4.656613e-10f;
    float size1_min = emitter->settings->endSizeMin;
    float size1_range = (emitter->settings->endSizeMax - size1_min) * 4.656613e-10f;
    float life_min = emitter->settings->lifeMin;
    float life_range = (emitter->settings->lifeMax - life_min) * 4.656613e-10f;
    float speed_min = emitter->settings->speedMin;
    float speed_range = (emitter->settings->speedMax - speed_min) * 4.656613e-10f;
    float spin_min = -emitter->settings->spin;
    float spin_range = (emitter->settings->spin + emitter->settings->spin) * 4.656613e-10f;
    float stretch_min = emitter->settings->stretchMin;
    float stretch_range = (emitter->settings->stretchMax - stretch_min) * 4.656613e-10f;
    float angle_min = emitter->angleMin;
    float angle_range = (emitter->angleMax - angle_min) * 4.656613e-10f;
    unsigned int color = emitter->settings->color & 0xFFFFFF;
    float alpha = (float)((emitter->settings->color >> 24) & 0xFF) + 0.9f;
    float drag = emitter->settings->drag;
    unsigned char keepStretch = emitter->settings->keepStretch;
    float radius = emitter->radius;
    float halfHeight = emitter->halfHeight;
    Vec3 *right = &emitter->right;
    Vec3 *up = &emitter->up;
    Vec3 *forward = &emitter->forward;
    Vec3 *center = &emitter->center;
    float phase = start;
    float seed = rand();
    int granted;

    while (wanted > 0) {
        Particle *particles = func_097AF0(&granted, system, wanted);
        Particle *particle;
        Particle *end;

        if (granted == 0)
            break;
        end = particles + granted;
        for (particle = particles; particle != end; particle++) {
            float seed1 = NextSeed(seed);
            float size0 = size0_min + size0_range * seed1;
            float seed2 = NextSeed(seed1);
            float size1 = size1_min + size1_range * seed2;
            float seed3 = NextSeed(seed2);
            float life = life_min + life_range * seed3;
            float seed4 = NextSeed(seed3);
            float speed = speed_min + speed_range * seed4;
            float seed5 = NextSeed(seed4);
            float spin = spin_min + spin_range * seed5;
            float seed6 = NextSeed(seed5);
            float turn = seed6 * 2.9258362e-09f + -3.1415927f;
            float seed7 = NextSeed(seed6);
            float stretch = stretch_min + stretch_range * seed7;
            float seed8 = NextSeed(seed7);
            float along = along_min + along_range * seed8;
            float angle;
            float cosine, sine;
            float turn_cosine, turn_sine;
            float spin_cosine, spin_sine;
            float rate;
            Vec3 position;
            Vec3 direction;

            seed = NextSeed(seed8);
            angle = angle_min + angle_range * seed;
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            if (cap < along) {
                along -= cap + halfHeight;
                Set(&position, center->x + up->x * along + right->x * radius, center->y + up->y * along + right->y * radius,
                    center->z + up->z * along + right->z * radius);
                Set(&direction, cosine * right->x, cosine * right->y, cosine * right->z);
            } else {
                float sign = 1.0f;

                if (along < 0.0f) {
                    along = -along;
                    sign = -1.0f;
                }
                along -= radius;
                Set(&position, center->x + up->x * (halfHeight * sign), center->y + up->y * (halfHeight * sign),
                    center->z + up->z * (halfHeight * sign));
                Set(&position, position.x + right->x * along, position.y + right->y * along, position.z + right->z * along);
                Set(&direction, cosine * sign * up->x, cosine * sign * up->y, cosine * sign * up->z);
            }
            Set(&direction, direction.x + forward->x * sine, direction.y + forward->y * sine, direction.z + forward->z * sine);
            rate = 1.0f / life;
            turn_cosine = cosf(turn);
            turn_sine = Sqrt(1.0f - turn_cosine * turn_cosine);
            if (turn < 0.0f)
                turn_sine = -turn_sine;
            particle->turnX = turn_cosine;
            particle->turnY = turn_sine;
            spin_cosine = cosf(spin);
            spin_sine = Sqrt(1.0f - spin_cosine * spin_cosine);
            if (spin < 0.0f)
                spin_sine = -spin_sine;
            particle->spinY = spin_sine;
            particle->spinX = spin_cosine;
            Vec3_Copy(&particle->position, &position);
            Vec3_Scale(&particle->velocity, &direction, speed);
            particle->age = 1.0f - phase * rate;
            particle->rate = rate;
            particle->drag = drag;
            particle->color = color;
            particle->size = size1;
            particle->sizeRange = size0 - size1;
            particle->alpha = alpha;
            particle->stretch = stretch;
            particle->stretchY = keepStretch ? stretch : 1.0f;
            phase += step;
        }
        wanted -= granted;
    }
}
