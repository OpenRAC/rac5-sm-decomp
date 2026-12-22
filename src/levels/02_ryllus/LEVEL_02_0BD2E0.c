/* RAC5 role
 * Symbol: func_0BD2E0
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_024FD0,
 *   func_024E60, func_025088 and func_025280 for the slot in D_0024CFF0, and
 *   passes the results to the slot setters func_0BDB08 and func_0BDB20.
 *   func_0BE170 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BD2E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BD2E0 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_00211780[];
extern int D_00211870[];
extern int D_00211960[];
extern int D_00211968[];
extern int D_0024CFF0;

extern GadgetInfo *func_024FD0(unsigned int slot, int step);
extern void func_0BDB08(unsigned int index, unsigned int value);
extern void *func_024E60(unsigned int slot, int step);
extern long func_025088(int slot, int bank);
extern int func_025C38(int slot, int bank);
extern void func_0BE170(int index);
extern float func_025280(int slot, int bank);
extern void func_0BDB20(int index, float value);

void func_0BD2E0(int i)
{
    int slot;

    if (D_00211780[i] == 1) {
        D_00211870[i] = 1;
        return;
    }
    if (D_00211780[i] == 2) {
        D_00211870[i] = 0;
        return;
    }
    if (D_00211780[i] == 3) {
        D_00211870[i] = 0;
        return;
    }
    slot = D_0024CFF0;
    if (slot != 0) {
        func_0BDB08(i, func_024FD0(slot, -1)->icon);
        D_00211870[i] = 0;
        if (func_024E60(slot, -1) != 0) {
            if (func_025088(slot, -1) != 0) {
                if (slot != D_00211960[i] || D_00211968[i] != func_025C38(slot, -1)) {
                    func_0BE170(i);
                }
                func_0BDB20(i, func_025280(slot, -1));
                D_00211870[i] = 1;
            } else {
                func_0BDB20(i, 1.0f);
                D_00211870[i] = 2;
            }
        }
    }
    D_00211960[i] = slot;
    D_00211968[i] = func_025C38(slot, -1);
}
