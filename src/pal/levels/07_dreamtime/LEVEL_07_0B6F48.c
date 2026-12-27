/* RAC5 role
 * Symbol: func_0B6F48
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B7C00
 */
extern int D_00210968[];
extern unsigned int D_00210970[];
extern int D_00210980[];
extern int D_00210998[];

void func_0B7270(int slot, void *arg);
int func_0CC368(unsigned int slot);
void func_0CC078(unsigned char arg);
void func_047D90(void);
int func_0B8080(int arg);

void func_0B6F48(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_00210998[slot] = 0;
    v = D_00210968[slot];
    if (v != 0) {
        v = v - 1;
        D_00210968[slot] = v;
        if (v == 0) {
            func_0B7270(slot, 0);
        } else {
            func_0CC368(slot);
            func_0CC078(0x10);
            v = D_00210980[slot];
            if (v != 0) {
                D_00210980[slot] = v - 1;
            } else {
                state = D_00210970[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_047D90();
                        D_00210998[slot] = 1;
                        func_0B8080(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_047D90();
                        D_00210998[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_047D90();
                        D_00210998[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
