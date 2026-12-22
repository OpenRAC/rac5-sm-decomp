/* RAC5 role
 * Symbol: func_0B0260
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_022448,
 *   func_0222D8, func_022500 and func_0226F8 for the slot in D_002019E0, and
 *   passes the results to the slot setters func_0B0A88 and func_0B0AA0.
 *   func_0B10F0 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B0260; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B0260 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_001CD440[];
extern int D_001CD530[];
extern int D_001CD620[];
extern int D_001CD628[];
extern int D_002019E0;

extern GadgetInfo *func_022448(unsigned int slot, int step);
extern void func_0B0A88(unsigned int index, unsigned int value);
extern void *func_0222D8(unsigned int slot, int step);
extern long func_022500(int slot, int bank);
extern int func_023058(int slot, int bank);
extern void func_0B10F0(int index);
extern float func_0226F8(int slot, int bank);
extern void func_0B0AA0(int index, float value);

void func_0B0260(int i)
{
    int slot;

    if (D_001CD440[i] == 1) {
        D_001CD530[i] = 1;
        return;
    }
    if (D_001CD440[i] == 2) {
        D_001CD530[i] = 0;
        return;
    }
    if (D_001CD440[i] == 3) {
        D_001CD530[i] = 0;
        return;
    }
    slot = D_002019E0;
    if (slot != 0) {
        func_0B0A88(i, func_022448(slot, -1)->icon);
        D_001CD530[i] = 0;
        if (func_0222D8(slot, -1) != 0) {
            if (func_022500(slot, -1) != 0) {
                if (slot != D_001CD620[i] || D_001CD628[i] != func_023058(slot, -1)) {
                    func_0B10F0(i);
                }
                func_0B0AA0(i, func_0226F8(slot, -1));
                D_001CD530[i] = 1;
            } else {
                func_0B0AA0(i, 1.0f);
                D_001CD530[i] = 2;
            }
        }
    }
    D_001CD620[i] = slot;
    D_001CD628[i] = func_023058(slot, -1);
}
