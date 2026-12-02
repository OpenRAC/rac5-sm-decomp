/* USA LEVEL_04 0x17BD70, pinned with gnu-ee-trial.
 * Linked body 532/520 bytes, 115 differing words.
 * First differing word at +0x0.
 * Recover the float-constant scheduling across the two retail query sites. The two-site C alternative reduces code size but increases the difference.
 */

/* Reacquires a target after expiring the previous exclusion. */
typedef struct {
    float elapsed;
    char unknown[0x104];
    char *target;
    char *excluded;
    float time_left;
    char unknown_114[4];
    unsigned short exclusion_frames;
} TargetState;

extern char *func_1D5470(int, char *, char *, int, int, float, float, float, float);
extern int func_17BCC8(char *);
extern int func_1D63B8(void *, void *, void *, void *, float);
extern int func_1D60A8(void *, float *, char *, char *, float *);
extern float D_00243710[];

void func_17BD70(char *object)
{
    TargetState *state = *(TargetState **)(object + 0x58);
    int *definition = *(int **)(object + 0x54);
    char *position = object + 0x30;
    char *old_target;
    char *result;
    int hit;

    if (state->excluded && --state->exclusion_frames == 0)
        state->excluded = 0;

    old_target = state->target;
    if (state->elapsed >= 0.1666666716f) {
        result = func_1D5470(*definition, object, position, 0, (int)state->excluded,
                             0.0f, 1.0e30f, 0.9238795042f, 1.0001000166f);
    } else {
        result = func_1D5470(*definition, object, position, 0, (int)state->excluded,
                             100.0f, 1.0e30f, 0.9238795042f, 1.0001000166f);
        state->target = result ? *(char **)result : 0;
        if (state->target)
            goto have_target;
        result = func_1D5470(*definition, object, position, 0, (int)state->excluded,
                             100.0f, 1.0e30f, -1.0001000166f, 1.0001000166f);
    }
    state->target = result ? *(char **)result : 0;
    if (!state->target && !func_17BCC8(object))
        return;

have_target:
    hit = func_1D63B8((void *)*definition, position, old_target,
                      state->target, state->time_left / 20.0f);
    if (hit) {
        state->target = (char *)hit;
        object[0x46] = 1;
    } else {
        hit = func_1D60A8((void *)*definition, (float *)position, old_target,
                          state->target, D_00243710);
        if (!hit)
            return;
        state->target = (char *)hit;
        object[0x46] = 0;
    }
    object[0x45] = 4;
}
