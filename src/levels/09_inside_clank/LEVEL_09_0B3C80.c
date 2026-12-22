/* RAC5 role
 * Symbol: func_0B3C80
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_023968,
 *   func_0237F8, func_023A20 and func_023C18 for the slot in D_0021D260, and
 *   passes the results to the slot setters func_0B44A8 and func_0B44C0.
 *   func_0B4B10 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B3C80; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B3C80 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_001E65C0[];
extern int D_001E66B0[];
extern int D_001E67A0[];
extern int D_001E67A8[];
extern int D_0021D260;

extern GadgetInfo *func_023968(unsigned int slot, int step);
extern void func_0B44A8(unsigned int index, unsigned int value);
extern void *func_0237F8(unsigned int slot, int step);
extern long func_023A20(int slot, int bank);
extern int func_0245D0(int slot, int bank);
extern void func_0B4B10(int index);
extern float func_023C18(int slot, int bank);
extern void func_0B44C0(int index, float value);

void func_0B3C80(int i)
{
    int slot;

    if (D_001E65C0[i] == 1) {
        D_001E66B0[i] = 1;
        return;
    }
    if (D_001E65C0[i] == 2) {
        D_001E66B0[i] = 0;
        return;
    }
    if (D_001E65C0[i] == 3) {
        D_001E66B0[i] = 0;
        return;
    }
    slot = D_0021D260;
    if (slot != 0) {
        func_0B44A8(i, func_023968(slot, -1)->icon);
        D_001E66B0[i] = 0;
        if (func_0237F8(slot, -1) != 0) {
            if (func_023A20(slot, -1) != 0) {
                if (slot != D_001E67A0[i] || D_001E67A8[i] != func_0245D0(slot, -1)) {
                    func_0B4B10(i);
                }
                func_0B44C0(i, func_023C18(slot, -1));
                D_001E66B0[i] = 1;
            } else {
                func_0B44C0(i, 1.0f);
                D_001E66B0[i] = 2;
            }
        }
    }
    D_001E67A0[i] = slot;
    D_001E67A8[i] = func_0245D0(slot, -1);
}
