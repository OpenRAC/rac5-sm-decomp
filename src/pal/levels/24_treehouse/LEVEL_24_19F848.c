/* RAC5 role
 * Symbol: func_19F848
 * Name: StepOntoGround
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Does nothing when the configured height is almost zero.
 *   Otherwise it predicts the object's position two steps ahead, raises it by
 *   the height and asks func_01E7C0 for the ground below. When a hit with flag
 *   bit 0 clear is no farther than the height, it adds the displacement to the
 *   object's position, stores a time computed as the square root of twice the
 *   height times 0.0111 and sets mode 3. Returns 1 in that case and 0
 *   otherwise.
 * Evidence: func_01E7C0 receives the drop down to the global level
 *   D_001FB604, the point and a collision mask, and returns the distance and a
 *   contact record. The meaning of mode 3 is inferred from the stored time and
 *   is still unproven.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1A0C58
 */

/* LEVEL_24.REL:0x1A0C58 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Hit {
    char pad_00[0xC];
    unsigned char flags_0C;
    char pad_0D[0x13];
} Hit;

typedef struct Object {
    char pad_00[0x20];
    Vec3 velocity_20;
    float pad_2C;
    Vec3 position_30;
} Object;

typedef struct Config {
    char pad_00[0x28];
    float step_28;
    float pad_2C;
    float height_30;
} Config;

typedef struct State {
    char pad_00[0x3C];
    float time_3C;
    int mode_40;
} State;

extern float sqrtf(float x);
extern float D_001FB604;
extern int func_01E7C0(float drop, float *distance, Hit *hit, Vec3 *position, int mask, int flags);

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int func_19F848(State *state, Object *object, Vec3 *delta, Config *config)
{
    Vec3 point;
    Hit hit;
    float distance;

    if (config->height_30 <= 0.00001f)
        return 0;
    AddScaled(&point, &object->position_30, &object->velocity_20, config->step_28 + config->step_28);
    point.y += config->height_30;
    if ((func_01E7C0(point.y - D_001FB604, &distance, &hit, &point, 0x838, 0) & 0xFF) && ((hit.flags_0C ^ 1) & 1)
        && distance <= config->height_30) {
        Add(&object->position_30, &object->position_30, delta);
        state->time_3C = sqrtf((config->height_30 + config->height_30) * (0.011111112f * STEP * STEP));
        state->mode_40 = 3;
        return 1;
    }
    return 0;
}
