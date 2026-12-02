/* USA LEVEL_01.REL, 0x0574C8. Interpolate five track channels and
 * update their response state. */
typedef struct {
    float coordinate[3];
    float *values;
} TrackKey;

typedef struct {
    unsigned char reserved[4];
    TrackKey *keys;
    float *durations;
    unsigned char reserved_c[8];
    unsigned short count;
    unsigned char channels;
} ChannelTrack;

typedef struct {
    unsigned char reserved[0xC88];
    int key;
    float elapsed;
    unsigned char reserved_c90[0xD10 - 0xC90];
    float values[5];
    float target[5];
    float velocity[5];
    float position[5];
} TrackState;

extern int func_015990(ChannelTrack *, float);
extern void func_057428(float *, char *, float *, int);
extern float D_0020E950[5];
extern float D_00238EF8[5];

void func_0574C8(TrackState *state, ChannelTrack *track)
{
    float left[5];
    float right[5];
    int wrap = func_015990(track, 0.0625f);
    int count = track->count;
    TrackKey *keys = track->keys;
    float *durations = track->durations;
    int first = state->key;
    int stop = wrap ? first - count : -1;
    float delta_left = state->elapsed;
    float delta_right;
    float span;
    int last, i;

    while (first != stop) {
        int index = first < 0 ? first + count : first;

        if (keys[index].values)
            break;
        delta_left += durations[index];
        --first;
    }

    last = state->key + 1;
    delta_right = durations[state->key] - state->elapsed;
    stop = wrap ? last + count - 1 : count;
    while (last != stop) {
        int index = last < count ? last : last - count;

        delta_right += durations[index];
        if (keys[index].values)
            break;
        ++last;
    }

    span = delta_left + delta_right;
    if (first == -1 || !keys[first].values) {
        for (i = 0; i < 5; ++i)
            left[i] = state->values[i];
    } else {
        func_057428(left, (char *)state, keys[first].values, track->channels);
        for (i = 0; i < 5; ++i)
            state->values[i] = left[i];
    }

    if (last == count || !keys[last].values) {
        for (i = 0; i < 5; ++i)
            right[i] = state->values[i];
    } else {
        func_057428(right, (char *)state, keys[last].values, track->channels);
    }

    if (span < 0.00048828125f) {
        for (i = 0; i < 5; ++i)
            state->target[i] = right[i];
    } else {
        float ratio = delta_left / span;

        for (i = 0; i < 5; ++i)
            state->target[i] = left[i] + (right[i] - left[i]) * ratio;
    }

    for (i = 0; i < 5; ++i) {
        float error = state->position[i] - state->target[i];
        float momentum = (state->velocity[i] + error * D_0020E950[i])
                       * D_00238EF8[i];

        error = momentum + error * D_00238EF8[i];
        state->position[i] = error + state->target[i];
        state->velocity[i] = momentum - error * D_0020E950[i];
    }
}

/* Local linked comparison at LEVEL_01: 880 of 848 bytes, 215 differing words, first at +0x0.
 * Recover the five-channel copies and stack layout before changing the loops.
 */
