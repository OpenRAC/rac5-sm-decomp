/*
 * USA LEVEL_17:15BDE0, 1416 bytes. GNU EE division-delay trial compiler.
 * The strict link emits 1268 bytes in all three placements and differs by 349
 * words starting at +0x00. The sqrtf import appears at +0x344 instead of +0x3AC.
 * Reopen with a verified two-axis spring implementation that reproduces the
 * retail number of single-precision updates and the sqrtf call position.
 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Target {
    Vec4 transform[4];
} Target;

typedef struct Voice Voice;

typedef struct State {
    Target *target;
    Voice *voice;
    char pad08[4];
    float x_velocity, z_velocity;
    char pad14[0x14];
    float height, height_velocity;
} State;

typedef struct Object {
    Vec4 transform[4];
    char pad40[0x18];
    State *state;
} Object;

typedef struct Input {
    char pad00[0x10];
    float lateral;
    int flags;
    char pad18[4];
    float lateral_amount, vertical_amount;
} Input;

typedef struct SoundPreset {
    char pad00[0x14];
    float ratio[4];
} SoundPreset;

typedef struct Spring {
    float accel, damping, limit;
} Spring;

extern SoundPreset *D_001B1570;
extern float D_0018E324;
extern const Spring D_001C82E8;
extern const Spring D_001C8318;

extern int func_018558(int mode);
extern unsigned int func_07A2A8(int flags);
extern unsigned int func_07A2E0(int flags);
extern void func_073C48(Object *object, int sound, Voice **handle,
                        int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_073DB0(char *voice);
extern float sqrtf(float value);
extern void func_037618(Target *target);
extern int func_079F40(int mode);
extern void func_15C678(Object *object, Target *target);

static __inline__ void step_spring(int steps, float goal, float *value,
                                  float *velocity, float accel, float damping, float limit)
{
    while (steps > 0) {
        *velocity = (goal - *value) * accel - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
        steps--;
    }
}

static __inline__ int spring_steps(void)
{
    int measured = (int)(D_0018E324 * 59.998802185058594f);

    return measured < 2 ? measured : 2;
}

void func_15BDE0(Object *object, Input *input, float elapsed)
{
    State *state;
    Target *target;
    float lateral, vertical;
    float x_goal, z_goal;
    float len2, inv;
    float height_goal;
    SoundPreset *sound;

    if (func_018558(6))
        return;

    state = object->state;
    target = state->target;
    lateral = 0.0f;
    vertical = 0.0f;
    if (func_07A2A8(input->flags))
        lateral = 1.0f;
    if (func_07A2E0(input->flags))
        lateral -= 1.0f;
    if (lateral == 0.0f)
        lateral = input->lateral_amount;
    if (input->flags & 0x10)
        vertical = 1.0f;
    if (input->flags & 0x40)
        vertical -= 1.0f;
    if (vertical == 0.0f)
        vertical = input->vertical_amount;

    x_goal = target->transform[2].x;
    z_goal = target->transform[2].z;
    if (!(__builtin_fabsf(input->lateral) <= 1.0e-5f)) {
        float steer = input->lateral * lateral;

        x_goal += target->transform[0].x * steer;
        z_goal += target->transform[0].z * steer;
        sound = D_001B1570;
        if (sound && !state->voice) {
            func_073C48(object, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                        sound->ratio[0], sound->ratio[1], sound->ratio[2], sound->ratio[3]);
        }
    } else if (state->voice) {
        func_073DB0((char *)state->voice);
        state->voice = 0;
    }

    step_spring(spring_steps(), x_goal, &object->transform[2].x, &state->x_velocity,
                D_001C82E8.accel, D_001C82E8.damping, D_001C82E8.limit);
    step_spring(spring_steps(), z_goal, &object->transform[2].z, &state->z_velocity,
                D_001C82E8.accel, D_001C82E8.damping, D_001C82E8.limit);
    len2 = object->transform[2].x * object->transform[2].x
         + object->transform[2].z * object->transform[2].z;
    if (!(len2 < 2.384185791015625e-7f)) {
        inv = 1.0f / sqrtf(len2);
        object->transform[2].x = inv * object->transform[2].x;
        object->transform[2].z = inv * object->transform[2].z;
    }
    object->transform[2].y = 0.0f;
    object->transform[0].x = object->transform[2].z;
    object->transform[0].z = -object->transform[2].x;
    object->transform[0].y = 0.0f;

    height_goal = state->height + vertical * 6.0f * elapsed;
    if (height_goal < -0.6f)
        height_goal = -0.6f;
    else if (0.4f < height_goal)
        height_goal = 0.4f;
    step_spring(spring_steps(), height_goal, &state->height, &state->height_velocity,
                D_001C8318.accel, D_001C8318.damping, D_001C8318.limit);

    func_037618(state->target);
    if (func_079F40(0x10) & 0x1000)
        func_15C678(object, state->target);
}
