/* RAC5 role
 * Symbol: func_0AE760
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AF3B8
 */
extern int D_001CD2E8[];
extern unsigned int D_001CD2F0[];
extern int D_001CD300[];
extern int D_001CD318[];

void func_0AEAA0(int slot, void *arg);
int func_0C3BD0(unsigned int slot);
void func_0C38E0(unsigned char arg);
void func_0407A8(void);
int func_0AF8B0(int arg);

void func_0AE760(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001CD318[slot] = 0;
    v = D_001CD2E8[slot];
    if (v != 0) {
        v = v - 1;
        D_001CD2E8[slot] = v;
        if (v == 0) {
            func_0AEAA0(slot, 0);
        } else {
            func_0C3BD0(slot);
            func_0C38E0(0x10);
            v = D_001CD300[slot];
            if (v != 0) {
                D_001CD300[slot] = v - 1;
            } else {
                state = D_001CD2F0[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_0407A8();
                        D_001CD318[slot] = 1;
                        func_0AF8B0(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_0407A8();
                        D_001CD318[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_0407A8();
                        D_001CD318[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
