/*
 * USA Level 01: 156 of 160 expected bytes with the default GCC profile.
 * The first differing word is the branch at +0x24. Retry after identifying
 * the original timeout and sound fields and their ordering in a sibling.
 */

typedef struct {
    unsigned char pad_00[0x24];
    unsigned int tag;
} Tagged;

typedef struct {
    unsigned char pad_00[8];
    void *context;
    unsigned char pad_0c[0xc];
    float timeout;
} State;

typedef struct {
    unsigned char pad_00[0x40];
    Tagged *tagged;
    unsigned char pad_44[0x14];
    State *state;
} Object;

typedef struct {
    unsigned char pad_00[0x14];
    float ratio[4];
} Sound;

typedef struct Voice Voice;

extern Sound *D_00208E00;
extern int func_1B5030(void *context, void *entry, int mode);
extern void func_0809D0(Object *object, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);

void func_1B3E10(char *self, int entry)
{
    Object *object = (Object *)self;
    State *state;
    Sound *sound;

    if (object->tagged->tag == 0x63670C2B) {
        state = object->state;
        if (func_1B5030(state->context, (void *)entry, 0) != 0) {
            state->timeout = 5.0f;
            sound = D_00208E00;
            if (sound != 0) {
                float volume = sound->ratio[0];
                float pitch = sound->ratio[1];
                float minimum = sound->ratio[2];
                float maximum = sound->ratio[3];
                func_0809D0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                            volume, pitch, minimum, maximum);
            }
        }
    }
}
