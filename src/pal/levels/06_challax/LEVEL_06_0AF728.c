/* RAC5 role
 * Symbol: func_0AF728
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B03D0
 */
extern int D_001EB568[];
extern unsigned int D_001EB570[];
extern int D_001EB580[];
extern int D_001EB598[];

void func_0AFA38(int slot, void *arg);
int func_0C4C08(unsigned int slot);
void func_0C4918(unsigned char arg);
void func_043EE8(void);
int func_0B0848(int arg);

void func_0AF728(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001EB598[slot] = 0;
    v = D_001EB568[slot];
    if (v != 0) {
        v = v - 1;
        D_001EB568[slot] = v;
        if (v == 0) {
            func_0AFA38(slot, 0);
        } else {
            func_0C4C08(slot);
            func_0C4918(0x10);
            v = D_001EB580[slot];
            if (v != 0) {
                D_001EB580[slot] = v - 1;
            } else {
                state = D_001EB570[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_043EE8();
                        D_001EB598[slot] = 1;
                        func_0B0848(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_043EE8();
                        D_001EB598[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_043EE8();
                        D_001EB598[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
