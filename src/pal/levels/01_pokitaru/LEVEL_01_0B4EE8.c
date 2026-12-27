/* RAC5 role
 * Symbol: func_0B4EE8
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B5BA0
 */
extern int D_001FC668[];
extern unsigned int D_001FC670[];
extern int D_001FC680[];
extern int D_001FC698[];

void func_0B5210(int slot, void *arg);
int func_0CA308(unsigned int value);
void func_0CA018(unsigned char arg);
void func_0477C0(void);
int func_0B6020(int arg);

void func_0B4EE8(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001FC698[slot] = 0;
    v = D_001FC668[slot];
    if (v != 0) {
        v = v - 1;
        D_001FC668[slot] = v;
        if (v == 0) {
            func_0B5210(slot, 0);
        } else {
            func_0CA308(slot);
            func_0CA018(0x10);
            v = D_001FC680[slot];
            if (v != 0) {
                D_001FC680[slot] = v - 1;
            } else {
                state = D_001FC670[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_0477C0();
                        D_001FC698[slot] = 1;
                        func_0B6020(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_0477C0();
                        D_001FC698[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_0477C0();
                        D_001FC698[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
