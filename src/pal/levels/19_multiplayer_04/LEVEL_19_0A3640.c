/* RAC5 role
 * Symbol: func_0A3640
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A4290
 */
extern int D_001AB868[];
extern unsigned int D_001AB870[];
extern int D_001AB880[];
extern int D_001AB898[];

void func_0A3988(int slot, void *arg);
int func_0B9100(unsigned int slot);
void func_0B8CB8(unsigned char arg);
void func_042528(void);
int func_0A4928(int arg);

void func_0A3640(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001AB898[slot] = 0;
    v = D_001AB868[slot];
    if (v != 0) {
        v = v - 1;
        D_001AB868[slot] = v;
        if (v == 0) {
            func_0A3988(slot, 0);
        } else {
            func_0B9100(slot);
            func_0B8CB8(0x10);
            v = D_001AB880[slot];
            if (v != 0) {
                D_001AB880[slot] = v - 1;
            } else {
                state = D_001AB870[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_042528();
                        D_001AB898[slot] = 1;
                        func_0A4928(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_042528();
                        D_001AB898[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_042528();
                        D_001AB898[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
