/* Rykan V, pinned: 1016/1016 bytes, first difference +0x0.
 * Reconcile the 17B088 target result and 040AF8 floating argument with the accepted declarations, then recover the impact and sound-call lifetimes.
 */

typedef struct Object Object;
typedef struct Target Target;

typedef struct {
    char pad00[0x20];
    void (*hit)(Target *target, int kind, int flags, float *point, void *context,
                Object *source, float amount);
} TargetType;

struct Target {
    char pad00[0x40];
    TargetType *type;
};

typedef struct {
    char pad00[6];
    unsigned char phase;
    char pad07[5];
    float near[3];
    char pad18[8];
    float far[3];
} Trail;

typedef struct {
    float elapsed;
    float speed;
    float acceleration;
} State;

struct Object {
    char pad00[0x20];
    float forward[4];
    float position[4];
    char pad40[5];
    unsigned char mode;
    char pad46[0x0E];
    State *state;
    Trail **trail;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float age;
};

typedef struct {
    char pad00[0x14];
    float volume, pitch, minimum, maximum;
} Sound;

typedef struct {
    float stiffness, damping, maxAcceleration;
} Spring;

typedef union {
    float data[8];
    struct {
        float values[5];
        int kind;
    } fields;
} TraceHit;

extern float D_00203F1C;
extern Spring D_00237028;
extern Sound *D_003AD504;

extern void func_082F58(Object *object, int notify);
extern void func_17B1C0(Object *object);
extern int func_17AF40(char *object);
extern Target *func_17B088(char *object);
extern void func_17B118(char *object);
extern void func_040AF8(int kind, int flags, float *point, float *direction,
                       Object *source, float amount);
extern void func_1208D0(float *start, float *end, float *segment);
extern int func_021E18(float *segment, float *fraction, float *hit);
extern void func_0872A0(Object *object, int sound, void *handle, int loop, int c4, int b1,
                        unsigned char priority, int b0, float f0, float f1, float f2, float f3);

static inline void PlayImpactSound(Object *object)
{
    Sound *sound = D_003AD504;
    if (sound != 0)
        func_0872A0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                     sound->volume, sound->pitch, sound->minimum, sound->maximum);
}

void func_17A920(Object *object)
{
    State *state = object->state;
    Trail **slot = object->trail;
    float origin[3], movement[3];
    float stiffness, damping, limit;
    Target *target;
    int steps[2];
    int count;
    int i;

    object->age += 1.0f;
    if (60.0f < object->age) {
        func_082F58(object, 1);
        return;
    }

    steps[1] = 2;
    steps[0] = (int)(D_00203F1C * 59.998802f);
    count = steps[steps[0] > 1];
    stiffness = D_00237028.stiffness;
    damping = D_00237028.damping;
    limit = D_00237028.maxAcceleration;
    if (count > 0) {
        do {
            float acceleration = (0.33333334f - state->speed) * stiffness -
                                 state->acceleration * damping;
            state->acceleration = acceleration;
            if (limit < acceleration)
                state->acceleration = limit;
            else if (acceleration < -limit)
                state->acceleration = -limit;
            state->speed += state->acceleration;
            --count;
        } while (count != 0);
    }

    for (i = 0; i < 3; ++i) {
        origin[i] = object->position[i];
        movement[i] = state->speed * object->forward[i];
        object->position[i] = origin[i] + movement[i];
    }

    if (*slot == 0)
        func_17B1C0(object);
    if (*slot != 0) {
        for (i = 0; i < 3; ++i)
            (*slot)->near[i] += movement[i];
        for (i = 0; i < 3; ++i)
            (*slot)->far[i] += movement[i];
        (*slot)->phase += 110;
    }

    state->elapsed += 1.0f;
    if (!(3.0f < state->elapsed))
        return;

    if (func_17AF40((char *)object)) {
        func_040AF8(1, 1, object->position, object->forward, object, 1.0f);
    } else {
        target = func_17B088((char *)object);
        if (target == 0) {
            float segment[9];
            float fraction;
            TraceHit hit;
            func_1208D0(origin, object->position, segment);
            if (!func_021E18(segment, &fraction, hit.data) || hit.fields.kind != 1)
                return;
            for (i = 0; i < 3; ++i)
                object->position[i] = origin[i] + segment[6 + i] * fraction;
            PlayImpactSound(object);
            object->age = 0.0f;
            object->mode = 2;
            object->flags |= 0x08000000;
            return;
        }
        target->type->hit(target, 1, 1, object->position, 0, object, 1.0f);
    }
    PlayImpactSound(object);
    func_17B118((char *)object);
}
