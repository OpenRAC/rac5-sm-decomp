/* USA LEVEL_09.REL 0x17FF10. 356-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 364 linked bytes, 77 differing words, first differing word +0x8.
 * The initializer consumes two random values for each of the first eight
 * positions of the bounded scan. Recover the scan's source loop form and
 * sound argument scheduling.
 */

typedef struct Voice Voice;
typedef struct {
    char pad_00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct {
    float phase;
    char pad_04[0x218];
    float rate[8];
    float damping[8];
    float duration;
} State;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0x12];
    State *state;
} Obj;

extern Sound *D_001F2508;
extern void *memset(void *, int, unsigned int);
extern int rand(void);
extern void func_07D450(Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);

int func_17FF10(Obj *o)
{
    State *state = o->state;
    Sound *sound;
    unsigned int i;

    o->mode = 0;
    memset(state, 0, sizeof(*state));
    for (i = 0; i < 19; ++i) {
        if (i >= 8) {
            continue;
        }
        state->rate[i] = (float)rand() * 4.656612873077393e-10f * 0.5f + 1.0f;
        state->damping[i] = (float)rand() * 4.656612873077393e-10f * 0.14000004529953003f + 0.93f;
    }
    state->duration = 4.5f;
    state->phase = 2.0f;
    sound = D_001F2508;
    if (sound) {
        func_07D450(o, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->f14, sound->f18, sound->f1C, sound->f20);
    }
    return 1;
}
