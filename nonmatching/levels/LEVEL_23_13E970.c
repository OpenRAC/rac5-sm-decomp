/* Advances AirRaceSentry state and controls the proximity sound.
 * USA LEVEL_23.REL at 0x13E970. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_23.REL at 0x13E970, 396/392 bytes, 84 differing words, first at
 * +0x18.
 * The retail owner and state reads straddle the null branch. Reopen after
 * the dispatcher proves the object contract and the sound pointer carrier
 * has been reconciled with the accepted sound helper.
 */
typedef struct {
    char pad0[4];
    float cycle;
} Owner;

typedef struct Voice Voice;

typedef struct {
    char pad0[0xA8];
    float time;
    float distanceSquared;
    char padB0[4];
    Voice *voice;
} State;

typedef struct Obj {
    char pad0[0x45];
    unsigned char mode;
    char pad46[0xE];
    Owner *owner;
    State *state;
} Obj;

typedef struct {
    char pad0[0x14];
    float pitch, spread, inner, outer;
} Sound;

extern Sound *D_003636F0;
extern void func_13EE90(Obj *object);
extern void func_13F838(Obj *object);
extern void func_13ECB0(Obj *object);
extern void func_140010(Obj *object);
extern void func_077DD0(Obj *object, int sound, Voice **voice, int loop,
                        int c4, int b1, unsigned char prio, int b0,
                        float pitch, float spread, float inner, float outer);
extern void func_077F38(char *voice);

void func_13E970(Obj *object)
{
    Owner *owner = object->owner;
    State *state = object->state;
    float time;

    if (!object)
        return;
    time = state->time + 1.0f;
    state->time = time;
    if (time < 0.0f)
        state->time = owner->cycle - (0.0f - time);
    else if (owner->cycle < time)
        state->time = (time - owner->cycle) + 0.0f;

    switch (object->mode) {
    case 1:
        func_13EE90(object);
        func_13ECB0(object);
        break;
    case 2:
        func_13F838(object);
        func_13ECB0(object);
        break;
    case 3:
        func_140010(object);
        break;
    }

    if ((unsigned int)(object->mode - 1) < 2 && state->distanceSquared < 1225.0f) {
        if (!state->voice && D_003636F0) {
            Sound *sound = D_003636F0;
            func_077DD0(object, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                        sound->pitch, sound->spread, sound->inner, sound->outer);
        }
    } else if (state->voice) {
        func_077F38((char *)state->voice);
    }
}
