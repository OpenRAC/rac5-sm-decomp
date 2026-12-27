/* RAC5 role
 * Symbol: func_0ABCC8
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AC910
 */
extern int D_001CFA68[];
extern unsigned int D_001CFA70[];
extern int D_001CFA80[];
extern int D_001CFA98[];

void func_0ABFD8(int slot, void *arg);
int func_0C1140(unsigned int slot);
void func_0C0E50(unsigned char arg);
void func_040BA0(void);
int func_0ACDE8(int arg);

void func_0ABCC8(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001CFA98[slot] = 0;
    v = D_001CFA68[slot];
    if (v != 0) {
        v = v - 1;
        D_001CFA68[slot] = v;
        if (v == 0) {
            func_0ABFD8(slot, 0);
        } else {
            func_0C1140(slot);
            func_0C0E50(0x10);
            v = D_001CFA80[slot];
            if (v != 0) {
                D_001CFA80[slot] = v - 1;
            } else {
                state = D_001CFA70[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_040BA0();
                        D_001CFA98[slot] = 1;
                        func_0ACDE8(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_040BA0();
                        D_001CFA98[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_040BA0();
                        D_001CFA98[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
