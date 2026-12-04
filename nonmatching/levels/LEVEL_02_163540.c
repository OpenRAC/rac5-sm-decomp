/* USA LEVEL_02.REL 0x163540, 416-byte candidate.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 424 bytes, 96 differing words, first at +0xC.
 * The saved-register allocation and phase-table address materialization
 * differ. The event callback source keeps the special release action
 * reached from event 11.
 * To reopen, trace the indirect dispatch argument types and recover the
 * phase table base lifetime across the first call.
 */

typedef struct {
    char pad[0x64];
    float elapsed;
    char gap[8];
    int cooldown;
} State;

typedef struct {
    char pad[0x45];
    unsigned char mode;
    char gap[0x12];
    State *state;
} Object;

typedef struct {
    char pad[8];
    float limit;
    char gap[4];
} Timing;

extern Timing D_0022ED80[][4];
extern int D_0022F770;
extern int func_028A78(void);
extern void func_082F58(Object *object, int notify);
struct SlotState;
extern void func_017B58(Object *object, int enabled, struct SlotState *state, unsigned char index);
extern void func_163700(Object *object, unsigned char old_mode, unsigned char new_mode);

int func_163540(Object *object, int event, int start_cooldown, float elapsed)
{
    State *state = object->state;
    int variant = func_028A78();
    float limit = D_0022ED80[D_0022F770 - 1][variant].limit;

    if (object->mode == 11 && event == 7)
        return 1;
    if (event == 10) {
release:
        func_082F58(object, 1);
        return 3;
    }
    if (event == 6) {
        if (state->cooldown == 0 && start_cooldown != 0) {
            state->cooldown = 60;
            func_163700(object, object->mode, 10);
        }
        return 2;
    }
    if (event == 3 && state->elapsed < limit)
        func_017B58(object, 1, 0, 0);
    if (event == 7)
        func_017B58(object, 0, 0, 0);

    state->elapsed += elapsed;
    if (object->mode != 9 && limit <= state->elapsed) {
        func_017B58(object, 0, 0, 0);
        if (event == 11)
            goto release;
        func_163700(object, object->mode, 11);
        return 3;
    }
    return 2;
}
