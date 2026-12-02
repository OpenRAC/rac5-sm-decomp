/* USA LEVEL_01.REL:0x0510C8, 1668-byte candidate.
 * Pinned GNU EE tools at -O2 -G0 link 1552 bytes across 20 reviewed
 * placements. First differing word +0x00. The vector scratch copy and
 * component interpolation lower differently. Retry with the original vector
 * layout and the qualified block-copy route.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    const Vec4 *point;
} PointReference;

typedef struct {
    Vec4 movement;
    Vec4 direction;
    const PointReference *target;
    float travel_limit;
} MovementParameters;

typedef struct {
    char pad00[0x54];
    const MovementParameters *movement;
} Configuration;

typedef struct SND_Positional SND_Positional;

typedef struct {
    Vec4 start_position;
    Vec4 start_direction;
    const Configuration *configuration;
    unsigned int mode;
    float age, distance, speed;
    SND_Positional *sound;
} MovementState;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0xC2];
    unsigned short state;
    char pad104[4];
    unsigned short mode;
    char pad10A[0x2A];
    int field134;
    char pad138[0x30];
    int field168;
    char pad16C[0x48];
    Vec4 velocity;
    char pad1C4[0x3C];
    Vec4 direction;
    char pad210[0x2C];
    float speed23C, speed240;
    int field244;
    char pad248[0x354];
    char *animation;
} Actor;

extern MovementState D_00238CC8;
extern unsigned int D_001F3FB8;
extern const Vec4 D_00217E88;
extern void *memset(void *, int, unsigned int);
extern void func_050FF8(void *);
extern float func_07CA90(void *);
extern int func_07CAB8(char *, int);
extern void func_0EF930(unsigned int, float *);
extern void SND_StopPositionalSound__FP14SND_Positionalb(SND_Positional *, int);

static __inline__ float interpolate(float start, float end, float t)
{
    float squared;

    if (t <= 0.0001f)
        return start;
    if (0.999f <= t)
        return end;

    squared = t * t;
    return (end - start) * ((squared * -2.0f) * t + squared * 3.0f) + start;
}

void func_0510C8(Actor *actor)
{
    MovementState *state = &D_00238CC8;
    const MovementParameters *movement = state->configuration->movement;
    const Vec4 *target = movement->target->point;
    Vec4 offset;
    Vec4 position;

    memset(&offset, 0, sizeof(offset));
    offset.x = target->x;
    offset.y = target->y - 1.5f;
    offset.z = target->z;
    position = offset;

    switch (actor->mode) {
    case 1: {
        float t;

        state->age += 1.0f;
        t = state->age / 15.00059700012207f;
        if (1.0f < t)
            t = 1.0f;
        actor->direction.x = interpolate(state->start_direction.x, movement->direction.x, t);
        actor->direction.y = interpolate(state->start_direction.y, movement->direction.y, t);
        actor->direction.z = interpolate(state->start_direction.z, movement->direction.z, t);
        actor->position.x = interpolate(state->start_position.x, position.x, t);
        actor->position.y = interpolate(state->start_position.y, position.y, t);
        actor->position.z = interpolate(state->start_position.z, position.z, t);

        func_050FF8(actor);
        if (0.46666666865348816f < func_07CA90(actor->animation)) {
            actor->position.x = position.x;
            actor->position.w = position.w;
            actor->position.y = position.y;
            actor->position.z = position.z;
            actor->direction = movement->direction;
            state->mode = 2;
            state->speed = 0.0f;
        }
        return;
    }
    case 2:
        if (func_07CAB8(actor->animation, 0))
            state->mode = 3;
        break;
    case 3:
        break;
    default:
        return;
    }

    func_050FF8(actor);
    state->speed += 0.004f;
    if (0.3f < state->speed)
        state->speed = 0.3f;
    offset.x = state->speed * movement->movement.x;
    offset.y = state->speed * movement->movement.y;
    actor->position.x += offset.x;
    offset.z = state->speed * movement->movement.z;
    actor->position.y += offset.y;
    actor->position.z += offset.z;
    state->distance += state->speed;

    if (D_001F3FB8 % 3 == 0) {
        float effect_position[3];

        effect_position[0] = actor->position.x + D_00217E88.x * 1.5f;
        effect_position[1] = actor->position.y + D_00217E88.y * 1.5f;
        effect_position[2] = actor->position.z + D_00217E88.z * 1.5f;
        func_0EF930(15, effect_position);
    }
    if (movement->travel_limit - 2.0f <= state->distance) {
        SND_StopPositionalSound__FP14SND_Positionalb(state->sound, 1);
        actor->state = 4;
        actor->velocity = offset;
        actor->field168 = 2;
        actor->velocity.y = 0.0f;
        actor->field134 = 0;
        actor->field244 = 0;
        actor->speed240 = state->speed;
        actor->speed23C = state->speed;
    }
}
