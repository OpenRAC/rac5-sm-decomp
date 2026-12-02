/* USA LEVEL_03.REL:0x1C2F50. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 300/328 bytes, 71 differing words, first at
 * +0x28 at each of 3 isolated placements. Recover the byte-mode switch
 * lowering and compare the two reload paths after the state transition.
 */
typedef struct {
    char pad00[0x16];
    unsigned char kind;
} Child;

typedef struct {
    Child *child;
    void *active;
} Link;

typedef struct {
    char pad00[0xF4];
    unsigned short flags_short;
    char padF6[0xA];
    unsigned int flags;
    char pad104[2];
    unsigned char active;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Link *link;
    State *state;
} Obj;

typedef struct {
    char pad00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct Voice Voice;
extern Sound *D_003B3458;
extern void func_1C5120(Obj *obj);
extern void func_1C2EC8(char *obj, unsigned int state);
extern void func_0807B0(Obj *, int, Voice **, int, int, int, unsigned char, int,
                         float, float, float, float);

void func_1C2F50(Obj *obj, unsigned int previous, unsigned int mode)
{
    Link *link = obj->link;
    State *state = obj->state;
    previous &= 0xFF;
    mode &= 0xFF;
    switch (mode) {
    case 0:
        func_1C5120(obj);
        break;
    case 1:
        {
            unsigned int flags = state->flags | 8;
            Sound *sound;

            state->flags_short = flags;
            state->flags = flags;
            if (previous == 0) {
                sound = D_003B3458;
                if (sound != 0) {
                    func_0807B0(obj, (int)sound, 0, 0, 0, 0, 0, 1,
                                 sound->f14, sound->f18, sound->f1C, sound->f20);
                }
            }
        }
        break;
    case 2:
        {
            unsigned char active = 0;

            if (link->child != 0 && link->child->kind == 3)
                active = link->active != 0;
            state->active = active;
            if (active)
                func_1C5120(obj);
            else
                state->flags &= ~8u;
            state->flags_short = state->flags;
            func_1C2EC8((char *)obj, 3);
        }
        break;
    }
    obj->mode = mode;
}
