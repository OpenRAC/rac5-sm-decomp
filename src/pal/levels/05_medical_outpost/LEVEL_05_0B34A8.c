/* RAC5 role
 * Symbol: func_0B34A8
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B4150
 */
extern int D_001EB9E8[];
extern unsigned int D_001EB9F0[];
extern int D_001EBA00[];
extern int D_001EBA18[];

void func_0B37B8(int slot, void *arg);
int func_0C88B0(unsigned int slot);
void func_0C85C0(unsigned char arg);
void func_0453C0(void);
int func_0B45C8(int arg);

void func_0B34A8(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_001EBA18[slot] = 0;
    v = D_001EB9E8[slot];
    if (v != 0) {
        v = v - 1;
        D_001EB9E8[slot] = v;
        if (v == 0) {
            func_0B37B8(slot, 0);
        } else {
            func_0C88B0(slot);
            func_0C85C0(0x10);
            v = D_001EBA00[slot];
            if (v != 0) {
                D_001EBA00[slot] = v - 1;
            } else {
                state = D_001EB9F0[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_0453C0();
                        D_001EBA18[slot] = 1;
                        func_0B45C8(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_0453C0();
                        D_001EBA18[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_0453C0();
                        D_001EBA18[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
