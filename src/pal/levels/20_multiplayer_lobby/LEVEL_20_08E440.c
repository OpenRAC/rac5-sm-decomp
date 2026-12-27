/* RAC5 role
 * Symbol: func_08E440
 * Name: UpdateTextSlot
 * Kind: descriptive
 * Subsystem: HUD / Text slots
 * Confidence: high
 * Behavior: Clear the previous answer, count down the slot lifetime and close it at
 *   expiry. After the input delay, handle a single acknowledgment or two choices
 *   according to the slot state.
 * Evidence: ShowSlotText sets the state and delay. Mask 0x1000 gives answer 1 with cue 1
 *   in state 1 but answer 2 in state 2, where 0x4000 gives answer 1.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08F020
 */
extern int D_0010CDC8[];
extern unsigned int D_0010CDD0[];
extern int D_0010CDE0[];
extern int D_0010CDF8[];

void func_08E788(int slot, void *arg);
int func_0A3D58(unsigned int slot);
void func_0A3910(unsigned char arg);
void func_03D3B8(void);
int func_08F6B0(int arg);

void func_08E440(int slot, void *arg)
{
    unsigned int flags = (unsigned int)arg;
    int v;
    unsigned int state;

    D_0010CDF8[slot] = 0;
    v = D_0010CDC8[slot];
    if (v != 0) {
        v = v - 1;
        D_0010CDC8[slot] = v;
        if (v == 0) {
            func_08E788(slot, 0);
        } else {
            func_0A3D58(slot);
            func_0A3910(0x10);
            v = D_0010CDE0[slot];
            if (v != 0) {
                D_0010CDE0[slot] = v - 1;
            } else {
                state = D_0010CDD0[slot];
                switch (state) {
                case 1:
                    if (flags & 0x1000) {
                        func_03D3B8();
                        D_0010CDF8[slot] = 1;
                        func_08F6B0(1);
                    }
                    break;
                case 0:
                    break;
                case 2:
                    if (flags & 0x1000) {
                        func_03D3B8();
                        D_0010CDF8[slot] = 2;
                    } else if (flags & 0x4000) {
                        func_03D3B8();
                        D_0010CDF8[slot] = 1;
                    }
                    break;
                }
            }
        }
    }
}
