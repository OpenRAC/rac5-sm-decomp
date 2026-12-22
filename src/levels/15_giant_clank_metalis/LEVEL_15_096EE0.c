/* RAC5 role
 * Symbol: func_096EE0
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_01E9D8,
 *   func_01E868, func_01EA90 and func_01EC88 for the slot in D_0017DC60, and
 *   passes the results to the slot setters func_097728 and func_097760.
 *   func_097F00 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x096EE0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x096EE0 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_00151440[];
extern int D_00151530[];
extern int D_00151620[];
extern int D_00151628[];
extern int D_0017DC60;

extern GadgetInfo *func_01E9D8(unsigned int slot, int step);
extern void func_097728(unsigned int index, unsigned int value);
extern void *func_01E868(unsigned int slot, int step);
extern long func_01EA90(int slot, int bank);
extern int func_01F5E8(int slot, int bank);
extern void func_097F00(int index);
extern float func_01EC88(int slot, int bank);
extern void func_097760(int index, float value);

void func_096EE0(int i)
{
    int slot;

    if (D_00151440[i] == 1) {
        D_00151530[i] = 1;
        return;
    }
    if (D_00151440[i] == 2) {
        D_00151530[i] = 0;
        return;
    }
    if (D_00151440[i] == 3) {
        D_00151530[i] = 0;
        return;
    }
    slot = D_0017DC60;
    if (slot != 0) {
        func_097728(i, func_01E9D8(slot, -1)->icon);
        D_00151530[i] = 0;
        if (func_01E868(slot, -1) != 0) {
            if (func_01EA90(slot, -1) != 0) {
                if (slot != D_00151620[i] || D_00151628[i] != func_01F5E8(slot, -1)) {
                    func_097F00(i);
                }
                func_097760(i, func_01EC88(slot, -1));
                D_00151530[i] = 1;
            } else {
                func_097760(i, 1.0f);
                D_00151530[i] = 2;
            }
        }
    }
    D_00151620[i] = slot;
    D_00151628[i] = func_01F5E8(slot, -1);
}
