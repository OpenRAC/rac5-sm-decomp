/* RAC5 role
 * Symbol: func_0B7C50
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_023FD8,
 *   func_023E68, func_024090 and func_024288 for the slot in D_0023EEE0, and
 *   passes the results to the slot setters func_0B8498 and func_0B84D0.
 *   func_0B8BA8 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B7C50; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B7C50 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_002057C0[];
extern int D_002058B0[];
extern int D_002059A0[];
extern int D_002059A8[];
extern int D_0023EEE0;

extern GadgetInfo *func_023FD8(unsigned int slot, int step);
extern void func_0B8498(unsigned int index, unsigned int value);
extern void *func_023E68(unsigned int slot, int step);
extern long func_024090(int slot, int bank);
extern int func_024C40(int slot, int bank);
extern void func_0B8BA8(int index);
extern float func_024288(int slot, int bank);
extern void func_0B84D0(int index, float value);

void func_0B7C50(int i)
{
    int slot;

    if (D_002057C0[i] == 1) {
        D_002058B0[i] = 1;
        return;
    }
    if (D_002057C0[i] == 2) {
        D_002058B0[i] = 0;
        return;
    }
    if (D_002057C0[i] == 3) {
        D_002058B0[i] = 0;
        return;
    }
    slot = D_0023EEE0;
    if (slot != 0) {
        func_0B8498(i, func_023FD8(slot, -1)->icon);
        D_002058B0[i] = 0;
        if (func_023E68(slot, -1) != 0) {
            if (func_024090(slot, -1) != 0) {
                if (slot != D_002059A0[i] || D_002059A8[i] != func_024C40(slot, -1)) {
                    func_0B8BA8(i);
                }
                func_0B84D0(i, func_024288(slot, -1));
                D_002058B0[i] = 1;
            } else {
                func_0B84D0(i, 1.0f);
                D_002058B0[i] = 2;
            }
        }
    }
    D_002059A0[i] = slot;
    D_002059A8[i] = func_024C40(slot, -1);
}
