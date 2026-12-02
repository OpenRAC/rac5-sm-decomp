/* USA LEVEL_18.REL, 0x158840. Reset the multiplayer switcher.
 * GNU EE division padding reproduces all 460 bytes. The default profile
 * differs first at +0xCC and emits 452 bytes.
 * Reopen with the positional-sound and lookup contracts reconciled across
 * their accepted callers and the complete module link verified.
 */
typedef struct Voice Voice;

typedef struct GDE_Sound {
    char pad00[0x14];
    float volume_ratio;
    float pitch_ratio;
    float distance_ratio;
    float falloff_ratio;
} GDE_Sound;

typedef struct SwitcherState {
    int pending;
    int latched;
    char pad08[8];
    float startAngle;
    float endAngle;
    float angle;
    float angularSpeed;
    float angularAcceleration;
    float rotationAxis[3];
    int timerSlot;
    char pad34[0x40 - 0x34];
    unsigned char timerSetting;
    unsigned char previousSetting;
    unsigned char phasePending;
} SwitcherState;

typedef struct Switcher {
    float side[3];
    char pad0C[0x20 - 0x0C];
    float axis[3];
    char pad2C[4];
    float position[3];
    char pad3C[9];
    unsigned char mode;
    char pad46;
    unsigned char direction;
    char pad48[0x10];
    SwitcherState *state;
    char pad5C[0x70 - 0x5C];
    float timer;
} Switcher;

extern float D_001CE2C8[4];
extern GDE_Sound *D_001BF11C;
extern void func_1022B0(void *out, void *axis, float angle);
extern void func_11CA18(float a, float b, int index);
extern void func_072BC8(void *object, GDE_Sound *sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int start,
                        float f0, float f1, float f2, float f3);
extern float sqrtf(float value);

static inline void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static inline void CrossNormalize(float *out, const float *a, const float *b)
{
    float x;
    float y;
    float z;
    float lengthSquared;

    x = a[1] * b[2] - a[2] * b[1];
    out[0] = x;
    y = a[2] * b[0] - a[0] * b[2];
    out[1] = y;
    z = a[0] * b[1] - a[1] * b[0];
    out[2] = z;
    lengthSquared = x * x + y * y + z * z;
    if (!(lengthSquared < 0.0000002384185791015625f)) {
        float inv = 1.0f / sqrtf(lengthSquared);

        out[0] *= inv;
        out[1] *= inv;
        out[2] *= inv;
    }
}

void func_158840(Switcher *object)
{
    float axis[3];
    SwitcherState *state = object->state;
    GDE_Sound *sound;

    state->angle = state->endAngle;
    state->startAngle = state->endAngle;
    func_1022B0(axis, state->rotationAxis, state->endAngle);
    Copy3(object->axis, axis);
    CrossNormalize(object->side, D_001CE2C8, object->axis);

    state->previousSetting = state->timerSetting;
    if (state->timerSetting != 0xFF)
        func_11CA18((float)state->timerSetting * 1000.0f + 2.0f, 2.0f, state->timerSlot);

    sound = D_001BF11C;
    if (sound != 0)
        func_072BC8(object, sound, 0, 0, 0, 0, 0, 1,
                    sound->volume_ratio, sound->pitch_ratio, sound->distance_ratio, sound->falloff_ratio);

    object->mode = 0;
    object->timer = 0.0f;
}
