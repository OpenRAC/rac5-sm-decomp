/* RAC5 role
 * Symbol: func_1E3FC8
 * Name: StartTimedHop
 * Kind: descriptive
 * Subsystem: Movement / Hop
 * Confidence: medium
 * Behavior: Starts a hop when the configuration has a hop time above zero.
 *   It probes the ground below the position predicted after that time and
 *   requires a hit whose first flag bit is clear and whose distance is at most
 *   twice the hop height. It then stores the launch speed, solves for the two
 *   times at which the fall crosses the ground height, sets the play rate at
 *   0x34 to the ratio nearest to the current one, selects mode 4 and returns
 *   1. Otherwise it returns 0.
 * Evidence: func_0201F0 is the ground probe also used by the caller of this
 *   body; sqrtf and the constants 0.0111 and 0.0222 fit constant gravity at 90
 *   units per second squared divided by the frame rate. The reading of 0x34 as
 *   a rate is inferred from the time divided by a fall time.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1E5450
 */

/* LEVEL_04.REL:0x1E5450 */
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
    char pad_00[0x30];
    float height_30;
    float time_34;
} Config;

typedef struct State {
    char pad_00[0x34];
    float rate_34;
    char pad_38[4];
    float speed_3C;
    int mode_40;
} State;

extern float sqrtf(float x);
extern float D_00249F04;
extern int func_0201F0(float drop, float *distance, Hit *hit, Vec3 *position, int mask, int flags);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void SolveFall(float speed, float height, float *first, float *second)
{
    float b = -speed;
    float disc = b * b - height * (0.02222222462296486f * STEP * STEP);
    float root;

    *second = 0.0f;
    *first = *second;
    if (disc < 0.0f)
        return;
    root = sqrtf(disc);
    *second = (speed + root) * (89.99999f / STEP / STEP);
    *first = (speed - root) * (89.99999f / STEP / STEP);
}

int func_1E3FC8(State *state, Object *object, Vec3 *delta, Config *config)
{
    Vec3 point;
    Hit hit;
    float distance;
    float gap;
    float speed;
    float first;
    float second;
    float rate0;
    float rate1;

    if (config->time_34 <= 0.00001f)
        return 0;
    Add(&point, &object->position_30, delta);
    AddScaled(&point, &point, &object->velocity_20, config->time_34);
    point.y += config->height_30;
    if ((func_0201F0(point.y - D_00249F04, &distance, &hit, &point, 0x838, 0) & 0xFF) && ((hit.flags_0C ^ 1) & 1)
        && distance <= config->height_30 + config->height_30) {
        gap = config->height_30 - distance, speed = sqrtf((config->height_30 + config->height_30) * (0.01111111231148243f * STEP * STEP));
        state->speed_3C = speed;
        SolveFall(speed, gap, &first, &second);
        if (second > 0.0f && first > 0.0f) {
            rate1 = config->time_34 / second;
            rate0 = config->time_34 / first;
            if (__builtin_fabsf(state->rate_34 - rate1) < __builtin_fabsf(state->rate_34 - rate0))
                state->rate_34 = rate1;
            else
                state->rate_34 = rate0;
        } else if (second > 0.0f) {
            state->rate_34 = config->time_34 / second;
        } else {
            state->rate_34 = config->time_34 / first;
        }
        state->mode_40 = 4;
        return 1;
    }
    return 0;
}
