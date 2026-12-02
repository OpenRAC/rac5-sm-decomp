/* USA LEVEL_10.REL at 0x1A5138. gnu-ee-trial-divpad linked 1168/1192 bytes.
 * 242 differing words. First difference +0x00.
 * Recover the paired particle loop's inlined random-axis lifetime and compare its named sqrtf sites.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float values[16]; } Matrix;
typedef struct Preset Preset;

typedef struct {
    char effect[0x5C];
    Vec3 origin;
    Vec3 position;
    Vec3 velocity;
    float delay;
} Particle;
typedef struct {
    int field00;
    Particle particles[10];
    Matrix rotation;
    Vec3 axis;
    Vec3 offset;
    float angle;
    unsigned char active;
} State;
typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x1C];
    State *state;
} Object;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int D_0021192C;
extern Preset D_0022ED48;
extern void func_122030(Matrix *out, Vec3 *axis, float angle);
extern void func_1099B8(void *effect, unsigned int handle, Vec3 *origin,
                        Vec3 *position, Preset *preset);

static __inline__ void RandomAxis(Vec3 *axis)
{
    float angle, cosine, sine, radius;
    axis->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-9f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - axis->z * axis->z);
    axis->x = cosine * radius;
    axis->y = sine * radius;
}

static __inline__ void StartParticle(Particle *particle, const Object *object,
                                      const Vec3 *axis, int index, int reversed)
{
    float distance;
    particle->origin.x = object->position.x;
    particle->origin.y = object->position.y;
    particle->origin.z = object->position.z;
    particle->position.x = object->position.x;
    particle->position.y = object->position.y;
    particle->position.z = object->position.z;
    distance = (float)rand() * 4.656612873077393e-10f + 1.0f;
    if (reversed)
        distance = -distance;
    particle->velocity.x = distance * axis->x;
    particle->velocity.y = distance * axis->y;
    particle->velocity.z = distance * axis->z;
    func_1099B8(particle->effect, D_0021192C, &particle->origin,
                &particle->position, &D_0022ED48);
    particle->delay = (float)index * -0.1f;
}

int func_1A5138(Object *object)
{
    State *state = object->state;
    int i;

    state->field00 = 0;
    RandomAxis(&state->axis);
    state->angle = (float)rand() * 4.656612873077393e-10f * 0.10471974313259125f +
                   0.20943953096866608f;
    func_122030(&state->rotation, &state->axis, state->angle * 0.15f);
    for (i = 0; i < 10; i += 2) {
        Vec3 axis;
        Particle *first = &state->particles[i];
        first->origin.x = object->position.x;
        first->origin.y = object->position.y;
        first->origin.z = object->position.z;
        first->position.x = object->position.x;
        first->position.y = object->position.y;
        first->position.z = object->position.z;
        RandomAxis(&axis);
        {
            float distance = (float)rand() * 4.656612873077393e-10f + 1.0f;
            first->velocity.x = distance * axis.y;
            first->velocity.y = distance * axis.x;
            first->velocity.z = distance * axis.z;
        }
        func_1099B8(first->effect, D_0021192C, &first->origin,
                    &first->position, &D_0022ED48);
        first->delay = (float)i * -0.1f;
        {
            Vec3 direction;
            direction.x = axis.y;
            direction.y = axis.x;
            direction.z = axis.z;
            StartParticle(&state->particles[i + 1], object, &direction, i + 1, 1);
        }
    }
    state->offset.z = 0.0f;
    state->active = 1;
    state->offset.x = 0.0f;
    state->offset.y = 0.0f;
    return 1;
}
