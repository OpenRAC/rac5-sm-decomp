/* Provisional C reconstruction.
 * LEVEL_10.REL 0x1E2ED0 208/216 bytes, first differing word +0x40, 29 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Recover a grounded full-word use for the low flag and compare live ranges around the nested pointer checks.
 */

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x64 - 0x46];
    unsigned int flags;
} Moby;

typedef struct {
    char pad00[0x2C];
    void *volume;
    char pad30[0x44 - 0x30];
    Moby *first;
    Moby *second;
    Moby *required;
} LocalState;

typedef struct Obj {
    char pad[0x54];
    LocalState *state;
} Obj;

extern unsigned int D_0023EADC;
extern void func_019910(float *);
extern unsigned int func_0199C8(void);
extern float func_0149A8(void);
extern int func_084D08(void *, const float *);

int func_1E2ED0(Obj *obj)
{
    LocalState *state = obj->state;
    Moby *required;
    float point[3];

    func_019910(point);
    if (func_0199C8() == D_0023EADC) {
        point[1] = func_0149A8();
    }
    required = state->required;
    if (required != 0) {
        unsigned char ready = (required->flags & 1) != 0 && required->state == 1;

        if (ready) {
            return 0;
        }
    }
    if (func_084D08(state->volume, point) != 0) {
        return 1;
    }
    {
        Moby *first = state->first;
        Moby *second;
        unsigned char active = 0;

        if (first != 0 && first->state == 7) {
            active = 1;
        } else {
            second = state->second;
            if (second != 0 && second->state == 7) {
                active = 1;
            }
        }
        return active;
    }
}
