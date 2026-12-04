/* USA LEVEL_17 136480, BuryBlossomShot update. Pinned GNU EE links 816 of
 * 836 bytes with 193 differing words from +0x4. Reopen with the notification
 * slot contract and verified collision result layout. The rand site moved.
 */
typedef struct Shot Shot;
typedef struct Target Target;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float playback14;
    float playback18;
    float playback1C;
    float playback20;
} Sound;

typedef struct {
    char pad00[0x20];
    int (*handle)(Target *target, int reason, int mode, const float *position,
                  const float *normal, Shot *source, float amount);
} Handler;

struct Target {
    char pad00[0x40];
    Handler *handler;
    char pad44[0x64 - 0x44];
    unsigned int flags;
};

typedef struct {
    float velocity[3];
    Target *linked;
    Voice *voice;
} ShotState;

struct Shot {
    char pad00[0x30];
    float position[3];
    char pad3C[0x45 - 0x3C];
    unsigned char mode;
    char pad46[0x58 - 0x46];
    ShotState *state;
    char pad5C[0x70 - 0x5C];
    float timer;
};

typedef struct {
    char pad00[8];
    float amount;
    char pad0C[0x14];
} HitPreset;

typedef struct {
    float position[3];
    float extent;
} ProbePoint;

typedef struct {
    float normal[3];
    float distance;
    unsigned int flags;
    unsigned int matched;
    char pad18[8];
} ProbeResult;

extern HitPreset D_001C2160[];
extern int D_001C3920;
extern Sound *D_001B0CFC;
extern Sound *D_001B0D00;
extern char D_001C4FB8[];
extern char D_001C01C8[];
extern char D_002D3F30[];

extern void func_1252D0(Target *target, int mode, int count);
extern float func_01D388(float *center, ProbeResult *result, ProbePoint *start,
                         int mask, int a, int b, float extent);
extern unsigned int func_01A3D8(Target **out, int max, float *center, int a,
                                 int b, int c, int d, float range);
extern void func_073C48(Shot *object, Sound *sound, Voice **voice, int loop,
                        int c4, int b1, unsigned char priority, int start,
                        float f0, float f1, float f2, float f3);
extern void func_0D5850(float *pos, ProbeResult *result, char *params);
extern void func_0CE948(float *pos, char *effect, char *params, float *count);
extern void func_06FF78(Shot *object);
extern int rand(void);

void func_136480(Shot *shot)
{
    ShotState *state = shot->state;
    unsigned char mode;

    if (state->linked != 0 && (state->linked->flags & 6) != 0)
        state->linked = 0;
    mode = shot->mode;
    if (mode == 0) {
        ProbePoint start;
        ProbeResult result;
        float center[4];
        Target *nearby[32];
        float particles;

        state->velocity[1] -= 0.0027777780778706074f;
        shot->position[0] += state->velocity[0];
        shot->position[1] += state->velocity[1];
        shot->position[2] += state->velocity[2];
        start.extent = 0.5f;
        start.position[0] = shot->position[0];
        start.position[1] = shot->position[1];
        start.position[2] = shot->position[2];
        center[3] = 1.0f;
        if (state->linked != 0)
            func_1252D0(state->linked, -1, 8);

        if (func_01D388(center, &result, &start, 0x28, 0, 0, start.extent) < start.extent) {
            unsigned int count = func_01A3D8(nearby, 32, center, 0x129, 0x101, 0xFFFF, 1, 1.5f);
            unsigned int index;
            int stay = 1;
            Sound *sound;

            for (index = 0; index < count; index++) {
                Target *target = nearby[index];
                if (target->handler->handle != 0 &&
                    target->handler->handle(target, 13, 2, center, 0, shot,
                                            D_001C2160[D_001C3920 - 16].amount) == 4)
                    stay = 0;
            }
            sound = D_001B0CFC;
            if (sound != 0)
                func_073C48(shot, sound, 0, 0, 0, 0, 0, 1, sound->playback14,
                            sound->playback18, sound->playback1C, sound->playback20);
            if (stay) {
                sound = D_001B0D00;
                if (sound != 0)
                    func_073C48(shot, sound, &state->voice, 0, 0, 0, 0, 1,
                                sound->playback14, sound->playback18,
                                sound->playback1C, sound->playback20);
                func_0D5850(center, &result, D_001C4FB8);
                particles = (float)(rand() % 5 + 25);
                func_0CE948(center, D_001C01C8, D_002D3F30, &particles);
                shot->mode = 1;
                shot->timer = 30.0f;
            } else {
                func_06FF78(shot);
            }
        }
        if (state->linked != 0)
            func_1252D0(state->linked, -9, 0);
    } else if (mode == 1) {
        shot->timer -= 1.0f;
        if (shot->timer <= 0.0f)
            func_06FF78(shot);
    }
}
