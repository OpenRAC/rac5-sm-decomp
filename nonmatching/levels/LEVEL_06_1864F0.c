/* LEVEL_06.REL [0x1864F0, 0x18673C), USA.
 * GNU EE divpad links 588/588 bytes, 94 differing words from +0x08.
 * Mode 2 resets the rotation and mode on a missing target, then reloads
 * and uses the target. The retail path contains that unguarded access.
 * Reopen with evidence for the original vector temporaries and live ranges
 * that restore the three named math calls to their retail sites.
 */
typedef struct Moby Moby;

typedef struct {
    char reserved[0x18];
    float rotation[4];
    char reserved_28[0x40];
    float start[3];
    char reserved_74[0x4c];
    float end[3];
    char reserved_cc[0x0e];
    unsigned char mode;
} CallbackState;

typedef struct {
    char reserved[0x44];
    Moby *target;
} Owner;

struct Moby {
    char reserved[0x20];
    float axis[4];
    float position[4];
    char reserved_40[0x14];
    Owner *owner;
    CallbackState *data;
};

extern float D_00206D18[4];
extern float D_00206D28[4];
extern float tanf(float angle);
extern void func_1198C8(float *out, float *axis, float angle);
extern float func_11A070(const float *left, const float *right, unsigned char normalized);
extern int func_014338(float *left, float *right);

void func_1864F0(Moby *moby)
{
    CallbackState *data = moby->data;
    Owner *owner = moby->owner;
    float delta[3];
    float length;
    float angle;

    if (data->mode == 1) {
        delta[0] = data->end[0] - data->start[0];
        angle = data->start[1] - data->end[1];
        delta[2] = data->end[2] - data->start[2];
        length = __builtin_sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);

        delta[0] = length * moby->axis[0];
        delta[1] = length * moby->axis[1];
        delta[2] = length * moby->axis[2];
        func_1198C8(data->rotation, D_00206D28, tanf(angle / length));
    } else if (data->mode == 2) {
        Moby *target = owner->target;
        float *rotation = data->rotation;
        if (target == 0) {
            rotation[0] = 0.0f;
            data->mode = 0;
            rotation[3] = 1.0f;
            rotation[1] = 0.0f;
            rotation[2] = 0.0f;
        }

        target = owner->target;
        delta[0] = target->position[0] - moby->position[0];
        delta[1] = target->position[1] - moby->position[1];
        delta[2] = target->position[2] - moby->position[2];
        length = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
        if (!(length < 0.0000002384185791015625f)) {
            float scale = 1.0f / __builtin_sqrtf(length);
            delta[0] *= scale;
            delta[2] *= scale;
            delta[1] *= scale;
        }
        angle = func_11A070(delta, moby->axis, 1);
        if (!func_014338(moby->axis, delta))
            angle = -angle;
        func_1198C8(rotation, D_00206D18, angle);
    } else {
        data->rotation[0] = 0.0f;
        data->rotation[3] = 1.0f;
        data->rotation[1] = 0.0f;
        data->rotation[2] = 0.0f;
    }
}
