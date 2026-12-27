/* RAC5 role
 * Symbol: func_0BFCC0
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C0978
 */
extern int D_00245528[];
extern unsigned int D_00245530[];
extern int D_00245540[];
extern int D_00245558[];

void func_0BFFE8(int slot, void *arg);
int func_0D5230(unsigned int slot);
void func_0D4F40(unsigned char arg);
void func_04C8C8(void);
int func_0C0F10(int arg);

void func_0BFCC0(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_00245558[slot] = 0;
    v = D_00245528[slot];
    if (v != 0) {
        v = v - 1;
        D_00245528[slot] = v;
        if (v == 0) {
            func_0BFFE8(slot, 0);
        } else {
            func_0D5230(slot);
            func_0D4F40(0x10);
            v = D_00245540[slot];
            if (v != 0) {
                D_00245540[slot] = v - 1;
            } else {
                state = D_00245530[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_04C8C8();
                        D_00245558[slot] = 1;
                        func_0C0F10(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_04C8C8();
                        D_00245558[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_04C8C8();
                        D_00245558[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
