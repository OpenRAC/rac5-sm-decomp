/* RAC5 role
 * Symbol: func_0B69D0
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_024670,
 *   func_024500, func_024728 and func_024920 for the slot in D_00235AE0, and
 *   passes the results to the slot setters func_0B71F8 and func_0B7210.
 *   func_0B7860 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B69D0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B69D0 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_001FC7C0[];
extern int D_001FC8B0[];
extern int D_001FC9A0[];
extern int D_001FC9A8[];
extern int D_00235AE0;

extern GadgetInfo *func_024670(unsigned int slot, int step);
extern void func_0B71F8(unsigned int index, unsigned int value);
extern void *func_024500(unsigned int slot, int step);
extern long func_024728(int slot, int bank);
extern int func_0252D8(int slot, int bank);
extern void func_0B7860(int index);
extern float func_024920(int slot, int bank);
extern void func_0B7210(int index, float value);

void func_0B69D0(int i)
{
    int slot;

    if (D_001FC7C0[i] == 1) {
        D_001FC8B0[i] = 1;
        return;
    }
    if (D_001FC7C0[i] == 2) {
        D_001FC8B0[i] = 0;
        return;
    }
    if (D_001FC7C0[i] == 3) {
        D_001FC8B0[i] = 0;
        return;
    }
    slot = D_00235AE0;
    if (slot != 0) {
        func_0B71F8(i, func_024670(slot, -1)->icon);
        D_001FC8B0[i] = 0;
        if (func_024500(slot, -1) != 0) {
            if (func_024728(slot, -1) != 0) {
                if (slot != D_001FC9A0[i] || D_001FC9A8[i] != func_0252D8(slot, -1)) {
                    func_0B7860(i);
                }
                func_0B7210(i, func_024920(slot, -1));
                D_001FC8B0[i] = 1;
            } else {
                func_0B7210(i, 1.0f);
                D_001FC8B0[i] = 2;
            }
        }
    }
    D_001FC9A0[i] = slot;
    D_001FC9A8[i] = func_0252D8(slot, -1);
}
