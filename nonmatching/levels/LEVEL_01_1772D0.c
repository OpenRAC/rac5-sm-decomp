/*
 * USA LEVEL_01:0x1772D0. Initializes the lightweight orbit state and records
 * the model indices for its five enabled channels. Index -1 is stored but
 * does not advance the count.
 * The pinned GNU EE link emits 476 of 480 bytes. The first difference
 * is the absent padding word at +0x60 before the second divide. Retry on
 * a compiler profile that reproduces the measured mixed division spacing.
 */

typedef struct {
    float range;
    unsigned char pad04[8];
    float start;
    signed char channels[0x10];
    int channelCount;
} OrbitState;

typedef struct {
    unsigned char pad00[0x2C];
    unsigned int frames;
    unsigned char pad30[8];
    float startDegrees;
    float endDegrees;
    unsigned char enabled[5];
} OrbitConfig;

typedef struct OrbitObject {
    unsigned char pad00[0x54];
    OrbitConfig *config;
    OrbitState *state;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[0x0F];
    unsigned char status;
} OrbitObject;

extern int func_082838(OrbitObject *object, int id);

static __inline__ void addChannel(OrbitObject *object, OrbitState *state, unsigned int id)
{
    int index = func_082838(object, id);

    state->channels[state->channelCount] = index;
    if ((signed char)index != -1) {
        state->channelCount++;
    }
}

int func_1772D0(OrbitObject *object)
{
    OrbitConfig *config;
    OrbitState *state;

    float start;
    float end;

    object->status = 0;
    config = object->config;
    object->flags |= 0x20;
    state = object->state;
    start = config->startDegrees * 3.141592741f / 180.0f;
    state->start = start;
    end = config->endDegrees;
    state->channelCount = 0;
    state->range = end * 3.141592741f / 180.0f - start;

    if (config->enabled[0]) {
        addChannel(object, state, 0x5D537D89);
    }
    if (config->enabled[1]) {
        addChannel(object, state, 0xD200B95F);
    }
    if (config->enabled[2]) {
        addChannel(object, state, 0xA50789C9);
    }
    if (config->enabled[3]) {
        addChannel(object, state, 0x2F1E61FF);
    }
    if (config->enabled[4]) {
        addChannel(object, state, 0xAC1FC630);
    }

    config->frames >>= 1;
    return 1;
}
