/* USA LEVEL_04 0x17AA38, gnu-ee-trial with gnu-ee-trial.
 * Linked body 500/504 bytes, 118 differing words.
 * First differing word at +0x0.
 * Recover float constant liveness at the two target-query calls to explain the larger candidate frame.
 */

/* Reacquires a target and records the selection path. */
typedef struct {
    char unknown[0xd8];
    char *target;
    char *fallback;
    char unknown_e0[0x74];
    float time_left;
} TargetState;

extern char *func_1D5470(int, char *, char *, int, int, float, float, float, float);
extern int func_1D63B8(void *, void *, void *, void *, float);
extern int func_1D60A8(void *, float *, char *, char *, float *);
extern float D_00243710[];

void func_17AA38(char *object)
{
    TargetState *state = *(TargetState **)(object + 0x58);
    int *definition = *(int **)(object + 0x54);
    char *old_target = state->target;
    char *position = object + 0x30;
    char *result;
    int hit;

    result = func_1D5470(*definition, object, position, 0, (int)state->fallback,
                         12.25f, 100.0f, 0.8660253882f, 1.0001000166f);
    state->target = result ? *(char **)result : 0;
    if (!state->target) {
        result = func_1D5470(*definition, object, position, 0, (int)state->fallback,
                             12.25f, 1.0e30f, -1.0001000166f, 1.0001000166f);
        state->target = result ? *(char **)result : 0;
        if (!state->target) {
            result = func_1D5470(*definition, object, position, 0, (int)state->fallback,
                                 0.0f, 1.0e30f, -1.0001000166f, 1.0001000166f);
            state->target = result ? *(char **)result : 0;
            if (!state->target) {
                char *fallback = state->fallback;
                state->fallback = 0;
                state->target = fallback;
            }
            object[0x45] = 1;
            *(float *)(object + 0x70) = 30.0f;
            if (!state->target) {
                object[0x45] = 2;
                return;
            }
        }
    }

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
