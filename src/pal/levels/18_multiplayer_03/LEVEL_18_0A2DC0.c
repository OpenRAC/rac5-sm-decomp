/* RAC5 role
 * Symbol: func_0A2DC0
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A3A10
 */
extern int D_001ABB68[];
extern unsigned int D_001ABB70[];
extern int D_001ABB80[];
extern int D_001ABB98[];

void func_0A3108(int slot, void *arg);
int func_0B8800(unsigned int slot);
void func_0B83B8(unsigned char arg);
void func_041AD8(void);
int func_0A40A8(int arg);

void func_0A2DC0(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001ABB98[slot] = 0;
    v = D_001ABB68[slot];
    if (v != 0) {
        v = v - 1;
        D_001ABB68[slot] = v;
        if (v == 0) {
            func_0A3108(slot, 0);
        } else {
            func_0B8800(slot);
            func_0B83B8(0x10);
            v = D_001ABB80[slot];
            if (v != 0) {
                D_001ABB80[slot] = v - 1;
            } else {
                state = D_001ABB70[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_041AD8();
                        D_001ABB98[slot] = 1;
                        func_0A40A8(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_041AD8();
                        D_001ABB98[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_041AD8();
                        D_001ABB98[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
