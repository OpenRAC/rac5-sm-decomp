/* USA LEVEL_06:0x187690, 996-byte body.
 * gnu-ee-trial-divpad, gnu-ee-trial, -O2 -G0. 952 bytes, 243 differing words,
 * first difference +0x0. Named import sites are still shifted.
 * Reopen: Recover the three-component stack lifetimes and effect-pointer
 * reloads before retrying the register allocation.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char padding00[4];
    unsigned char flag04;
    unsigned char flag05;
    unsigned char padding06[6];
    Vec3 origin;
    float value18;
    float directionY;
    union {
        Vec3 point;
        float directionX;
    } end;
    float value2C;
} Effect;

typedef struct {
    unsigned char padding00[0x30];
    Vec3 position;
} Target;

typedef struct {
    unsigned char padding00[0x5C];
    Vec3 origin;
    unsigned char padding68[0x2C];
    Effect *first;
    Effect *second;
    Effect *third;
    Effect *direction;
    unsigned char paddingA4[8];
    Target *target;
    unsigned char paddingB0[0x29];
    signed char radiusIndex;
} State;

typedef struct {
    unsigned char padding00[0x58];
    State *state;
} Object;

typedef struct {
    float radius;
    float other[3];
} RadiusEntry;

extern RadiusEntry D_00212304[];
extern int rand(void);
extern float sqrtf(float value);
extern float cosf(float angle);

static inline void copy_vec(Vec3 *destination, const Vec3 *source)
{
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
}

void func_187690(Object *object)
{
    State *state = object->state;
    Vec3 origin, point;
    const Vec3 *target;
    float distanceSquared, radius, scale, angle, cosine, sine;
    Effect *direction;

    if (state->target == 0)
        return;

    copy_vec(&origin, &state->origin);
    target = &state->target->position;
    point.x = origin.x - target->x;
    point.y = origin.y - target->y;
    point.z = origin.z - target->z;
    distanceSquared = point.x * point.x + point.y * point.y + point.z * point.z;
    radius = D_00212304[state->radiusIndex].radius;
    if (distanceSquared <= radius * radius) {
        state->first->flag05 = 1;
        state->second->flag05 = 1;
        state->third->flag05 = 1;
        return;
    }
    if (!(distanceSquared < 2.384185791015625e-7f)) {
        scale = radius / sqrtf(distanceSquared);
        point.x *= scale;
        point.z *= scale;
        point.y *= scale;
    }
    target = &state->target->position;
    point.x += target->x;
    point.y += target->y;
    point.z += target->z;

    copy_vec(&state->first->origin, &origin);
    copy_vec(&state->first->end.point, &point);
    state->first->flag05 = 0;
    copy_vec(&state->second->origin, &origin);
    copy_vec(&state->second->end.point, &point);
    state->second->flag05 = 0;
    copy_vec(&state->third->origin, &origin);
    copy_vec(&state->third->end.point, &point);
    scale = ((float)rand() * 4.6566128730773926e-10f) * 0.20000002f + 0.1f;
    state->third->value2C = scale;
    state->third->value18 = scale;
    state->third->flag05 = 0;

    direction = state->direction;
    angle = ((float)rand() * 4.6566128730773926e-10f) * 6.2831855f - 3.1415927f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    direction->end.directionX = cosine;
    direction->directionY = sine;
    scale = ((float)rand() * 4.6566128730773926e-10f) * 0.4f + 0.1f;
    state->direction->value18 = scale;
    copy_vec(&state->direction->origin, &origin);
    state->direction->flag04 = 0;
}
