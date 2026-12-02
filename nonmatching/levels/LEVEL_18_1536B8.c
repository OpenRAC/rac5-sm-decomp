/* USA LEVEL_18.REL:0x1536B8, Geyser update. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef struct Voice Voice;

typedef struct Definition {
    char pad00[0x20];
    int (*damage)(Object *, int, int, Vec3 *, void *, Object *, float);
} Definition;

typedef struct Geyser {
    char pad00[0xC];
    float phase, rise;
    Voice *voice;
    unsigned char hit;
} Geyser;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Definition *definition;
    char pad44;
    unsigned char phase;
    char pad46[0x12];
    Geyser *state;
    char pad5C[0x14];
    float timer;
};

typedef struct Player {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0xB8];
    int ready;
    char padF8[0x4A4];
    Object *owner;
} Player;

typedef struct Sound {
    char pad00[0x14];
    float ratios[4];
} Sound;

extern Sound *D_001BF0AC;
extern Player *func_111648(float *, float *);
extern Player *func_111AA0(int);
extern int func_036BE8(Player *);
extern int func_0FCA30(Vec3 *, float, float, float, Vec3 *);
extern void func_072BC8(Object *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern long long func_064860(char *);
extern void func_0648C0(int, int, int, int, float, float);
extern void SND_StopPositionalSound__FP14SND_Positionalb(Voice *, int);
extern float sinf(float);

void func_1536B8(Object *object, float dt)
{
    Geyser *state = object->state;
    float time = object->timer + dt;
    float distance, height;
    int i;

    object->timer = time;
    switch (object->phase) {
    case 0:
        if (func_111648(&object->pos.x, &distance) && distance < 64.0f) {
            object->timer = 0.0f;
            object->phase = 1;
        }
        break;
    case 1:
        if (0.8f < time) {
            Sound *sound;

            state->phase = 0.0f;
            object->phase = 2;
            object->timer = 0.0f;
            sound = D_001BF0AC;
            if (sound) {
                func_072BC8(object, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                            sound->ratios[0], sound->ratios[1],
                            sound->ratios[2], sound->ratios[3]);
            }
        }
        break;
    case 2:
        state->phase += dt / 2.4f;
        state->rise = sinf(state->phase * 3.1415927f);
        height = state->rise * 4.0f;
        if (!state->hit) {
            for (i = 0; i < 2; ++i) {
                Player *player = func_111AA0(i);

                if (player && player->ready && !func_036BE8(player)) {
                    Vec3 point = player->pos;
                    Vec3 base = object->pos;

                    point.y += 0.6f;
                    base.y += 0.4f;
                    if (func_0FCA30(&point, 0.4f, 0.45f, height, &base)) {
                        Object *target = player->owner;

                        target->definition->damage(target, 0, 2, &object->pos,
                                                   0, object, 25.0f);
                        state->hit = 1;
                        if (func_064860((char *)target))
                            func_0648C0((int)target, 0, 0, 0, 0.0f, 0.0f);
                    }
                }
            }
        }
        if (2.4f < object->timer) {
            state->phase = 0.0f;
            object->timer = 0.0f;
            object->phase = 0;
            state->hit = 0;
            if (state->voice) {
                SND_StopPositionalSound__FP14SND_Positionalb(state->voice, 1);
                state->voice = 0;
            }
        }
        break;
    }
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 804/752 bytes and 200 differing words. First difference at +0x0.
 * Recover the mode dispatch and the two loop vectors through the named sinf and voice-stop calls.
 */
