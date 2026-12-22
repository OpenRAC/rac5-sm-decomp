/* RAC5 role
 * Symbol: func_0B4F78
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_023608,
 *   func_023498, func_0236C0 and func_0238B8 for the slot in D_002217E0, and
 *   passes the results to the slot setters func_0B57A0 and func_0B57B8.
 *   func_0B5E08 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B4F78; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B4F78 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_001EBB40[];
extern int D_001EBC30[];
extern int D_001EBD20[];
extern int D_001EBD28[];
extern int D_002217E0;

extern GadgetInfo *func_023608(unsigned int slot, int step);
extern void func_0B57A0(unsigned int index, unsigned int value);
extern void *func_023498(unsigned int slot, int step);
extern long func_0236C0(int slot, int bank);
extern int func_024270(int slot, int bank);
extern void func_0B5E08(int index);
extern float func_0238B8(int slot, int bank);
extern void func_0B57B8(int index, float value);

void func_0B4F78(int i)
{
    int slot;

    if (D_001EBB40[i] == 1) {
        D_001EBC30[i] = 1;
        return;
    }
    if (D_001EBB40[i] == 2) {
        D_001EBC30[i] = 0;
        return;
    }
    if (D_001EBB40[i] == 3) {
        D_001EBC30[i] = 0;
        return;
    }
    slot = D_002217E0;
    if (slot != 0) {
        func_0B57A0(i, func_023608(slot, -1)->icon);
        D_001EBC30[i] = 0;
        if (func_023498(slot, -1) != 0) {
            if (func_0236C0(slot, -1) != 0) {
                if (slot != D_001EBD20[i] || D_001EBD28[i] != func_024270(slot, -1)) {
                    func_0B5E08(i);
                }
                func_0B57B8(i, func_0238B8(slot, -1));
                D_001EBC30[i] = 1;
            } else {
                func_0B57B8(i, 1.0f);
                D_001EBC30[i] = 2;
            }
        }
    }
    D_001EBD20[i] = slot;
    D_001EBD28[i] = func_024270(slot, -1);
}
