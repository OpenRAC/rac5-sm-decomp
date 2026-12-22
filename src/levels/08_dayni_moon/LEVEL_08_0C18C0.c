/* RAC5 role
 * Symbol: func_0C18C0
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_024EF0,
 *   func_024D80, func_024FA8 and func_0251A0 for the slot in D_00284D70, and
 *   passes the results to the slot setters func_0C20E8 and func_0C2100.
 *   func_0C2750 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C18C0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C18C0 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_00245680[];
extern int D_00245770[];
extern int D_00245860[];
extern int D_00245868[];
extern int D_00284D70;

extern GadgetInfo *func_024EF0(unsigned int slot, int step);
extern void func_0C20E8(unsigned int index, unsigned int value);
extern void *func_024D80(unsigned int slot, int step);
extern long func_024FA8(int slot, int bank);
extern int func_025B58(int slot, int bank);
extern void func_0C2750(int index);
extern float func_0251A0(int slot, int bank);
extern void func_0C2100(int index, float value);

void func_0C18C0(int i)
{
    int slot;

    if (D_00245680[i] == 1) {
        D_00245770[i] = 1;
        return;
    }
    if (D_00245680[i] == 2) {
        D_00245770[i] = 0;
        return;
    }
    if (D_00245680[i] == 3) {
        D_00245770[i] = 0;
        return;
    }
    slot = D_00284D70;
    if (slot != 0) {
        func_0C20E8(i, func_024EF0(slot, -1)->icon);
        D_00245770[i] = 0;
        if (func_024D80(slot, -1) != 0) {
            if (func_024FA8(slot, -1) != 0) {
                if (slot != D_00245860[i] || D_00245868[i] != func_025B58(slot, -1)) {
                    func_0C2750(i);
                }
                func_0C2100(i, func_0251A0(slot, -1));
                D_00245770[i] = 1;
            } else {
                func_0C2100(i, 1.0f);
                D_00245770[i] = 2;
            }
        }
    }
    D_00245860[i] = slot;
    D_00245868[i] = func_025B58(slot, -1);
}
