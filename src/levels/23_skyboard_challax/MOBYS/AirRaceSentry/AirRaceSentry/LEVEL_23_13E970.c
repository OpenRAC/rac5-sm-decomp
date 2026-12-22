/* RAC5 role
 * Symbol: func_13E970
 * Name: AirRaceSentry_Update
 * Kind: descriptive
 * Subsystem: Air race / Sentry
 * Confidence: high
 * Behavior: Per-frame update of an air race sentry. It advances the path
 *   position by one unit and wraps it to the path length, runs the handlers of
 *   modes 1, 2 and 3, and keeps a looping sound: in modes 1 and 2 with the
 *   stored squared distance below 1225 it starts the sound when none is
 *   playing, otherwise it stops the running one.
 * Evidence: Class callback AirRaceSentry::update. func_13ECB0 is the
 *   distance and visibility check, func_077DD0 starts a sound with a voice
 *   slot and func_077F38 stops it. The names of the individual modes are still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13E970; one complete USA placement
 */

/* LEVEL_23.REL:0x13E970 */
typedef struct {
    char pad00[4];
    float length;
} Path;

typedef struct {
    char pad00[0x14];
    float nearRange;
    float farRange;
    float volume;
    float pitch;
} Sound;

typedef struct {
    char pad00[0xA8];
    float position;
    float playerDistanceSquared;
    char padB0[4];
    char *voice;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Path *path;
    State *state;
} Sentry;

extern Sound *D_003636F0;

extern void func_13EE90(Sentry *sentry);
extern void func_13F838(Sentry *sentry);
extern void func_13ECB0(Sentry *sentry);
extern void func_140010(Sentry *sentry);
extern void func_077DD0(Sentry *sentry, Sound *sound, char **voice, int loop, int c4, int b1, int priority, int b0, float nearRange, float farRange, float volume, float pitch);
extern void func_077F38(char *voice);

static __inline__ void StartSound(Sentry *sentry, Sound *sound, char **voice)
{
    if (sound != 0) {
        func_077DD0(sentry, sound, voice, 0, 0, 0, 0, 1, sound->nearRange, sound->farRange, sound->volume, sound->pitch);
    }
}

static __inline__ void Wrap(float *out, const float *v, float low, const float *high)
{
    if (*v < low) {
        *out = *high - (low - *v);
    } else if (*v > *high) {
        *out = (*v - *high) + low;
    }
}

void func_13E970(Sentry *sentry)
{
    Path *path = sentry->path;
    State *state = sentry->state;
    float next;

    if (sentry != 0) {
        next = state->position + 1.0f;
        state->position = next;
        Wrap(&state->position, &next, 0.0f, &path->length);
        switch (sentry->mode) {
        case 0:
            break;
        case 1:
            func_13EE90(sentry);
            func_13ECB0(sentry);
            break;
        case 2:
            func_13F838(sentry);
            func_13ECB0(sentry);
            break;
        case 3:
            func_140010(sentry);
            break;
        }
        if ((unsigned int)(sentry->mode - 1) < 2 && state->playerDistanceSquared < 1225.0f) {
            if (state->voice == 0) {
                StartSound(sentry, D_003636F0, &state->voice);
            }
        } else if (state->voice != 0) {
            func_077F38(state->voice);
        }
    }
}
