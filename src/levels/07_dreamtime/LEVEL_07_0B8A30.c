/* RAC5 role
 * Symbol: func_0B8A30
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_024C38,
 *   func_024AC8, func_024CF0 and func_024EE8 for the slot in D_0024B3E0, and
 *   passes the results to the slot setters func_0B9258 and func_0B9270.
 *   func_0B98C0 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B8A30; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B8A30 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_00210AC0[];
extern int D_00210BB0[];
extern int D_00210CA0[];
extern int D_00210CA8[];
extern int D_0024B3E0;

extern GadgetInfo *func_024C38(unsigned int slot, int step);
extern void func_0B9258(unsigned int index, unsigned int value);
extern void *func_024AC8(unsigned int slot, int step);
extern long func_024CF0(int slot, int bank);
extern int func_0258A0(int slot, int bank);
extern void func_0B98C0(int index);
extern float func_024EE8(int slot, int bank);
extern void func_0B9270(int index, float value);

void func_0B8A30(int i)
{
    int slot;

    if (D_00210AC0[i] == 1) {
        D_00210BB0[i] = 1;
        return;
    }
    if (D_00210AC0[i] == 2) {
        D_00210BB0[i] = 0;
        return;
    }
    if (D_00210AC0[i] == 3) {
        D_00210BB0[i] = 0;
        return;
    }
    slot = D_0024B3E0;
    if (slot != 0) {
        func_0B9258(i, func_024C38(slot, -1)->icon);
        D_00210BB0[i] = 0;
        if (func_024AC8(slot, -1) != 0) {
            if (func_024CF0(slot, -1) != 0) {
                if (slot != D_00210CA0[i] || D_00210CA8[i] != func_0258A0(slot, -1)) {
                    func_0B98C0(i);
                }
                func_0B9270(i, func_024EE8(slot, -1));
                D_00210BB0[i] = 1;
            } else {
                func_0B9270(i, 1.0f);
                D_00210BB0[i] = 2;
            }
        }
    }
    D_00210CA0[i] = slot;
    D_00210CA8[i] = func_0258A0(slot, -1);
}
