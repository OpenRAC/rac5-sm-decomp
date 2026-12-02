/* USA LEVEL_22.REL, 0x1305B8.
 * Pinned GNU EE and SN link. 1028/1028 bytes at each placement, 237 differing words from +0x0.
 * Level 23 uses literal bindings.
 * Review the rank loop and frame first, then verify local symbol bindings independently at each placement.
 */

typedef struct {
    char pad00[0xC];
    unsigned char finish_lap;
} RaceConfig;

typedef struct {
    char pad00[0x40];
    void *racers[4];
    unsigned int laps[4];
    float progress[4];
    char pad70[0x20];
    unsigned char finished[4];
    int rank;
    int priority;
    unsigned int time;
    char padA0[0xD];
    unsigned char local_racer;
    unsigned char request;
    unsigned char ending;
    unsigned char allow_bonus;
    unsigned char race_kind;
} RaceState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    RaceConfig *config;
    RaceState *state;
} RaceController;

extern int D_00153C48;
extern float D_001668A8;
extern unsigned char D_00182B3C;
extern unsigned char D_00182B3E;

extern int func_0AA7E0(int value);
extern void func_105968(unsigned int value);
extern int func_105A18(int kind, int slot);
extern int func_106578(int value, int kind, int slot);
extern int func_131690(RaceController *controller, unsigned char request, int priority, float duration);
extern void func_131308(RaceController *controller, unsigned char index);
extern void func_12FE00(RaceController *controller, unsigned char mode, int next);
extern void func_09FBD8(unsigned int rank);
extern void func_130A68(RaceController *controller);
extern void func_021E60(int index, unsigned char value, unsigned char bit);
extern void func_105990(unsigned int value);
extern void func_130A30(RaceController *controller);

void func_1305B8(RaceController *controller)
{
    RaceState *state = controller->state;
    RaceConfig *config = controller->config;
    unsigned int index;
    unsigned int local;
    unsigned int previous;
    int rank = 0;
    int bonus = 0;

    ++state->time;
    func_0AA7E0(0x16);
    if (D_00153C48 != 0) {
        func_105968(1);
        previous = func_105A18(state->race_kind, 0xFF);
        if (previous == 0 || state->time < previous)
            func_106578(state->time, state->race_kind, 0xFF);
        func_131690(controller, 2, 3, 60.0f);
        state->ending = 1;
        D_00153C48 = 0;
        return;
    }

    for (index = 0; index < 4; ++index) {
        if (state->racers[index] != 0) {
            func_131308(controller, index);
            if (config->finish_lap <= state->laps[index] &&
                state->request == 0 && state->ending == 0) {
                if (index == state->local_racer) {
                    func_105968(1);
                    previous = func_105A18(state->race_kind, 0xFF);
                    if (previous == 0 || state->time < previous)
                        func_106578(state->time, state->race_kind, 0xFF);
                    func_131690(controller, 2, 3, 60.0f);
                } else {
                    func_105968(0);
                    func_12FE00(controller, controller->mode, 9);
                }
                state->ending = 1;
            }
        }
    }

    for (index = 0; index < 4; ++index) {
        if (state->racers[index] == 0)
            continue;
        local = state->local_racer;
        if (local == index || local >= 4)
            continue;
        if (state->laps[local] < state->laps[index]) {
            ++rank;
        } else if (state->laps[local] == state->laps[index]) {
            if (state->finished[index] != 0 && state->finished[local] == 0)
                ++rank;
            else if ((state->finished[index] != 0 || state->finished[local] == 0) &&
                     state->progress[local] < state->progress[index])
                ++rank;
        }
    }

    if (state->rank != rank && state->ending == 0)
        func_09FBD8(rank);
    state->rank = rank;
    func_130A68(controller);
    if (state->ending == 0 || state->allow_bonus == 0)
        return;

    if ((unsigned int)D_00182B3E - 1 < 0x3F) {
        bonus = 1;
        func_021E60(0x78, 0xFF, 2);
        D_00182B3E = 0x40;
        func_105990(1);
    } else if ((unsigned int)D_00182B3C - 1 < 0x3F) {
        if (D_001668A8 < (float)state->time) {
            D_00182B3C = 0x80;
        } else {
            bonus = 1;
            func_021E60(0x79, 0xFF, 4);
            D_00182B3C = 0x40;
            func_105990(1);
        }
    }

    if (bonus != 0) {
        if (state->request != 4)
            func_131690(controller, 4, 3, 60.0f);
    } else {
        func_130A30(controller);
    }
}
