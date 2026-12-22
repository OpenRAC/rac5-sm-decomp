/* RAC5 role
 * Symbol: func_0B12A0
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_022D78,
 *   func_022C08, func_022E30 and func_023028 for the slot in D_00222860, and
 *   passes the results to the slot setters func_0B1AC8 and func_0B1AE0.
 *   func_0B2160 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B12A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B12A0 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_001EB6C0[];
extern int D_001EB7B0[];
extern int D_001EB8A0[];
extern int D_001EB8A8[];
extern int D_00222860;

extern GadgetInfo *func_022D78(unsigned int slot, int step);
extern void func_0B1AC8(unsigned int index, unsigned int value);
extern void *func_022C08(unsigned int slot, int step);
extern long func_022E30(int slot, int bank);
extern int func_0239E0(int slot, int bank);
extern void func_0B2160(int index);
extern float func_023028(int slot, int bank);
extern void func_0B1AE0(int index, float value);

void func_0B12A0(int i)
{
    int slot;

    if (D_001EB6C0[i] == 1) {
        D_001EB7B0[i] = 1;
        return;
    }
    if (D_001EB6C0[i] == 2) {
        D_001EB7B0[i] = 0;
        return;
    }
    if (D_001EB6C0[i] == 3) {
        D_001EB7B0[i] = 0;
        return;
    }
    slot = D_00222860;
    if (slot != 0) {
        func_0B1AC8(i, func_022D78(slot, -1)->icon);
        D_001EB7B0[i] = 0;
        if (func_022C08(slot, -1) != 0) {
            if (func_022E30(slot, -1) != 0) {
                if (slot != D_001EB8A0[i] || D_001EB8A8[i] != func_0239E0(slot, -1)) {
                    func_0B2160(i);
                }
                func_0B1AE0(i, func_023028(slot, -1));
                D_001EB7B0[i] = 1;
            } else {
                func_0B1AE0(i, 1.0f);
                D_001EB7B0[i] = 2;
            }
        }
    }
    D_001EB8A0[i] = slot;
    D_001EB8A8[i] = func_0239E0(slot, -1);
}
