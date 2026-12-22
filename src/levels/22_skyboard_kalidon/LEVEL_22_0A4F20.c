/* RAC5 role
 * Symbol: func_0A4F20
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_01F4A8,
 *   func_01F338, func_01F560 and func_01F758 for the slot in D_001876E0, and
 *   passes the results to the slot setters func_0A5748 and func_0A5760.
 *   func_0A5DB0 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A4F20; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A4F20 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_0015BB40[];
extern int D_0015BC30[];
extern int D_0015BD20[];
extern int D_0015BD28[];
extern int D_001876E0;

extern GadgetInfo *func_01F4A8(unsigned int slot, int step);
extern void func_0A5748(unsigned int index, unsigned int value);
extern void *func_01F338(unsigned int slot, int step);
extern long func_01F560(int slot, int bank);
extern int func_0200B8(int slot, int bank);
extern void func_0A5DB0(int index);
extern float func_01F758(int slot, int bank);
extern void func_0A5760(int index, float value);

void func_0A4F20(int i)
{
    int slot;

    if (D_0015BB40[i] == 1) {
        D_0015BC30[i] = 1;
        return;
    }
    if (D_0015BB40[i] == 2) {
        D_0015BC30[i] = 0;
        return;
    }
    if (D_0015BB40[i] == 3) {
        D_0015BC30[i] = 0;
        return;
    }
    slot = D_001876E0;
    if (slot != 0) {
        func_0A5748(i, func_01F4A8(slot, -1)->icon);
        D_0015BC30[i] = 0;
        if (func_01F338(slot, -1) != 0) {
            if (func_01F560(slot, -1) != 0) {
                if (slot != D_0015BD20[i] || D_0015BD28[i] != func_0200B8(slot, -1)) {
                    func_0A5DB0(i);
                }
                func_0A5760(i, func_01F758(slot, -1));
                D_0015BC30[i] = 1;
            } else {
                func_0A5760(i, 1.0f);
                D_0015BC30[i] = 2;
            }
        }
    }
    D_0015BD20[i] = slot;
    D_0015BD28[i] = func_0200B8(slot, -1);
}
