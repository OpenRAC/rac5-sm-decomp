/* USA torso animation and positional sound helper. The Metalis link
 * has 512 of 548 bytes with 74 differing words from +0x4C. Retry
 * with the retail voice-start join and sound pointer lifetimes.
 */

typedef struct Actor Actor;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float parameters[4];
} Sound;

typedef struct {
    char pad00[0x40];
    unsigned int flags;
} ActorDamage;

typedef struct {
    char pad00[0x10];
    ActorDamage *damage;
} ActorInfo;

struct Actor {
    char pad00[0x40];
    ActorInfo *info;
    char pad44[2];
    unsigned char status;
};

typedef struct {
    float input;
    char pad04[0x78];
    unsigned int pending;
    void *entry;
    Voice *previous;
    Voice *current;
    Voice *loop;
    float weight;
    char pad94[0x10];
    float height;
    char padA8[0x18];
    float target_height;
    char padC4[8];
    unsigned int ticks;
    unsigned char status;
    unsigned char animation;
} TorsoState;

typedef struct {
    float settings[4];
    unsigned char start_animation;
} Animation;

extern Animation D_00244498;
extern float D_002444B0[];
extern Sound *D_003B3DFC;
extern Sound *D_003B3E08;
extern Sound *D_003B3E0C;
extern int func_07FF30(Actor *object, int flag);
extern void func_0326E0(float *input, Actor *object, unsigned char *current,
                        float *scale, int table);
extern void func_083F98(Voice *sound);
extern void func_080188(Actor *object, unsigned int index, float blend,
                        int a, int b, float y);
extern void func_083E30(Actor *object, int sound, Voice **handle, int loop,
                        int flags, int b, unsigned char priority, int a,
                        float x, float y, float z, float w);

int func_1E2020(TorsoState *state, Actor *object, void *parameters,
                const void *configuration, int trigger, void *entry)
{
    Sound *sound;
    Voice **handle;

    ++state->ticks;
    if (state->animation == 3) {
        if (func_07FF30(object, 0))
            func_0326E0(&state->input, object, &state->animation,
                        D_002444B0, (int)&D_00244498);
        return 0;
    }

    if (trigger && !state->pending) {
        if (state->previous != 0) {
            func_083F98(state->previous);
            state->previous = 0;
        }
        state->status = 2;
        func_083F98(state->current);
        if (entry != 0) {
            state->animation = 3;
            state->weight = 255.0f;
            state->target_height += 0.75f;
            state->height += 0.75f;
            func_080188(object, 3, D_00244498.settings[3], 0, 1, 0.0f);
            state->entry = entry;
            object->status = 2;
            return 1;
        }
        object->status = 1;
        sound = D_003B3DFC;
        handle = 0;
    } else {
        func_0326E0(&state->input, object, &state->animation,
                    D_002444B0, (int)&D_00244498);
        if (state->animation != D_00244498.start_animation) {
            if (state->loop != 0)
                func_083F98(state->loop);
            return 0;
        }
        if (state->loop != 0)
            return 0;
        if (object->info->damage->flags & 1)
            sound = D_003B3E08;
        else
            sound = D_003B3E0C;
        handle = &state->loop;
    }

    if (sound != 0) {
        func_083E30(object, (int)sound, handle, 0, 0, 0, 0, 1,
                    sound->parameters[0], sound->parameters[1],
                    sound->parameters[2], sound->parameters[3]);
    }
    return 0;
}
