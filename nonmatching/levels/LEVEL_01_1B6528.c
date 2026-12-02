/* USA LEVEL_01.REL, pinned / gnu-ee-trial, -O2 -G0.
 * 660/676 linked bytes, 158 differing words, first difference +0x2C.
 * Reopening condition: Reconcile the collector wrapper contract and compare live slot state in the fixed-count enrollment loop.
 */

/* SwarmManager update. The active loop assumes each enrolled child exists. */
typedef struct SwarmChild {
    char pad_00[0x45];
    unsigned char phase;
} SwarmChild;

typedef struct SwarmOwner {
    char pad_00[0xF8];
    int selector;
} SwarmOwner;

typedef struct SwarmSlot {
    int kind;
    int index;
    char data[12];
} SwarmSlot;

typedef struct SwarmState {
    SwarmOwner *owner;
    SwarmSlot slot[5];
    SwarmChild *child[5];
    unsigned int count;
} SwarmState;

typedef struct SwarmManager {
    char pad_00[0x45];
    unsigned char phase;
    char pad_46[0x12];
    SwarmState *state;
    char pad_5C[0x14];
    float timer;
} SwarmManager;

extern int func_024C98(int category, int index, int selector);
extern void func_170108(SwarmChild *child, int index, int phase);
extern void func_170120(SwarmChild *child, SwarmSlot *slot, int phase);
extern void func_1B67D0(SwarmManager *manager);
extern int func_1B6830(SwarmManager *manager, float radius);
extern int func_1B6868(SwarmManager *manager);
extern void func_1B6A00(SwarmManager *manager);
extern int func_1B6A30(SwarmManager *manager);

void func_1B6528(SwarmManager *manager)
{
    int found = 0;
    SwarmState *state = manager->state;
    SwarmOwner *owner = state->owner;
    unsigned int i;

    if (manager->phase == 1) {
        manager->timer += 1.0f;
        if (manager->timer > 60.0f) {
            manager->phase = 2;
            goto check_phase;
        }
    }
    if (manager->phase == 2) {
        manager->timer = 12.0f;
        state->count = 0;
        found = func_1B6830(manager, 6.0f);
    } else if (manager->phase == 4) {
        found = func_1B6830(manager, 15.0f);
        if (found)
            func_1B6A00(manager);
    }

check_phase:
    if (found || manager->phase == 3) {
        manager->phase = 3;
        func_1B67D0(manager);
        if (func_1B6868(manager)) {
            for (i = 0; i < state->count; ++i) {
                SwarmChild *child = state->child[i];
                if ((child->phase == 5 || child->phase == 3) && state->slot[i].kind == 0)
                    func_170108(child, state->slot[i].index, 1);
            }
            return;
        }
    } else {
        if (!func_024C98(6, 13, owner->selector) || manager->phase < 2)
            return;
        manager->phase = 4;
        func_1B67D0(manager);
        if (func_1B6A30(manager)) {
            for (i = 0; i < 5; ++i) {
                SwarmChild *child = state->child[i];
                if (child && (child->phase == 5 || child->phase == 3)) {
                    if (state->slot[i].kind == 0)
                        func_170108(child, state->slot[i].index, 2);
                    else if (state->slot[i].kind == 1)
                        func_170120(child, &state->slot[i], 2);
                }
            }
            return;
        }
    }

    manager->phase = 2;
    func_1B6A00(manager);
}
