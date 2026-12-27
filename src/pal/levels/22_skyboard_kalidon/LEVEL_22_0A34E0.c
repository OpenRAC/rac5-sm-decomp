/* RAC5 role
 * Symbol: func_0A34E0
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A4128
 */
extern int D_0015B9E8[];
extern unsigned int D_0015B9F0[];
extern int D_0015BA00[];
extern int D_0015BA18[];

void func_0A37F0(int slot, void *arg);
int func_0B8850(unsigned int slot);
void func_0B8560(unsigned char arg);
void func_03D268(void);
int func_0A4570(int arg);

void func_0A34E0(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_0015BA18[slot] = 0;
    v = D_0015B9E8[slot];
    if (v != 0) {
        v = v - 1;
        D_0015B9E8[slot] = v;
        if (v == 0) {
            func_0A37F0(slot, 0);
        } else {
            func_0B8850(slot);
            func_0B8560(0x10);
            v = D_0015BA00[slot];
            if (v != 0) {
                D_0015BA00[slot] = v - 1;
            } else {
                state = D_0015B9F0[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_03D268();
                        D_0015BA18[slot] = 1;
                        func_0A4570(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_03D268();
                        D_0015BA18[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_03D268();
                        D_0015BA18[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
