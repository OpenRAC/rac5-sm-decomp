/* RAC5 role
 * Symbol: func_0BC1D8
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_0242F0,
 *   func_024180, func_0243A8 and func_0245A0 for the slot in D_002502F0, and
 *   passes the results to the slot setters func_0BCA00 and func_0BCA18.
 *   func_0BD068 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BC1D8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BC1D8 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_00215C80[];
extern int D_00215D70[];
extern int D_00215E60[];
extern int D_00215E68[];
extern int D_002502F0;

extern GadgetInfo *func_0242F0(unsigned int slot, int step);
extern void func_0BCA00(unsigned int index, unsigned int value);
extern void *func_024180(unsigned int slot, int step);
extern long func_0243A8(int slot, int bank);
extern int func_024F58(int slot, int bank);
extern void func_0BD068(int index);
extern float func_0245A0(int slot, int bank);
extern void func_0BCA18(int index, float value);

void func_0BC1D8(int i)
{
    int slot;

    if (D_00215C80[i] == 1) {
        D_00215D70[i] = 1;
        return;
    }
    if (D_00215C80[i] == 2) {
        D_00215D70[i] = 0;
        return;
    }
    if (D_00215C80[i] == 3) {
        D_00215D70[i] = 0;
        return;
    }
    slot = D_002502F0;
    if (slot != 0) {
        func_0BCA00(i, func_0242F0(slot, -1)->icon);
        D_00215D70[i] = 0;
        if (func_024180(slot, -1) != 0) {
            if (func_0243A8(slot, -1) != 0) {
                if (slot != D_00215E60[i] || D_00215E68[i] != func_024F58(slot, -1)) {
                    func_0BD068(i);
                }
                func_0BCA18(i, func_0245A0(slot, -1));
                D_00215D70[i] = 1;
            } else {
                func_0BCA18(i, 1.0f);
                D_00215D70[i] = 2;
            }
        }
    }
    D_00215E60[i] = slot;
    D_00215E68[i] = func_024F58(slot, -1);
}
