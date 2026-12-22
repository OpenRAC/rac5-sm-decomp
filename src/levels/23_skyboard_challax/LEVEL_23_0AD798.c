/* RAC5 role
 * Symbol: func_0AD798
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_022710,
 *   func_0225A0, func_0227C8 and func_0229C0 for the slot in D_00202F60, and
 *   passes the results to the slot setters func_0ADFC0 and func_0ADFD8.
 *   func_0AE628 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AD798; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AD798 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_001CFBC0[];
extern int D_001CFCB0[];
extern int D_001CFDA0[];
extern int D_001CFDA8[];
extern int D_00202F60;

extern GadgetInfo *func_022710(unsigned int slot, int step);
extern void func_0ADFC0(unsigned int index, unsigned int value);
extern void *func_0225A0(unsigned int slot, int step);
extern long func_0227C8(int slot, int bank);
extern int func_023320(int slot, int bank);
extern void func_0AE628(int index);
extern float func_0229C0(int slot, int bank);
extern void func_0ADFD8(int index, float value);

void func_0AD798(int i)
{
    int slot;

    if (D_001CFBC0[i] == 1) {
        D_001CFCB0[i] = 1;
        return;
    }
    if (D_001CFBC0[i] == 2) {
        D_001CFCB0[i] = 0;
        return;
    }
    if (D_001CFBC0[i] == 3) {
        D_001CFCB0[i] = 0;
        return;
    }
    slot = D_00202F60;
    if (slot != 0) {
        func_0ADFC0(i, func_022710(slot, -1)->icon);
        D_001CFCB0[i] = 0;
        if (func_0225A0(slot, -1) != 0) {
            if (func_0227C8(slot, -1) != 0) {
                if (slot != D_001CFDA0[i] || D_001CFDA8[i] != func_023320(slot, -1)) {
                    func_0AE628(i);
                }
                func_0ADFD8(i, func_0229C0(slot, -1));
                D_001CFCB0[i] = 1;
            } else {
                func_0ADFD8(i, 1.0f);
                D_001CFCB0[i] = 2;
            }
        }
    }
    D_001CFDA0[i] = slot;
    D_001CFDA8[i] = func_023320(slot, -1);
}
