/* RAC5 role
 * Symbol: func_0B67B8
 * Name: UpdateWeaponSlotDisplay
 * Kind: descriptive
 * Subsystem: HUD / Weapon slots
 * Confidence: medium
 * Behavior: Updates one weapon slot display. Mode 1 forces its state to 1
 *   and modes 2 and 3 force it to 0. Otherwise the selected gadget slot
 *   supplies a value for the display, state 1 with the slot fill level or
 *   state 2 with a full level, and the slot and its bank are remembered for
 *   the next comparison.
 * Evidence: The function reads the gadget record accessors func_024540,
 *   func_0243D0, func_0245F8 and func_0247F0 for the slot in D_00250960, and
 *   passes the results to the slot setters func_0B6FE0 and func_0B6FF8.
 *   func_0B7648 runs only when the remembered slot or bank changed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B67B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B67B8 */
typedef struct GadgetInfo {
    unsigned char pad0[0x18];
    unsigned int icon;
} GadgetInfo;

extern int D_00214E40[];
extern int D_00214F30[];
extern int D_00215020[];
extern int D_00215028[];
extern int D_00250960;

extern GadgetInfo *func_024540(unsigned int slot, int step);
extern void func_0B6FE0(unsigned int index, unsigned int value);
extern void *func_0243D0(unsigned int slot, int step);
extern long func_0245F8(int slot, int bank);
extern int func_0251A8(int slot, int bank);
extern void func_0B7648(int index);
extern float func_0247F0(int slot, int bank);
extern void func_0B6FF8(int index, float value);

void func_0B67B8(int i)
{
    int slot;

    if (D_00214E40[i] == 1) {
        D_00214F30[i] = 1;
        return;
    }
    if (D_00214E40[i] == 2) {
        D_00214F30[i] = 0;
        return;
    }
    if (D_00214E40[i] == 3) {
        D_00214F30[i] = 0;
        return;
    }
    slot = D_00250960;
    if (slot != 0) {
        func_0B6FE0(i, func_024540(slot, -1)->icon);
        D_00214F30[i] = 0;
        if (func_0243D0(slot, -1) != 0) {
            if (func_0245F8(slot, -1) != 0) {
                if (slot != D_00215020[i] || D_00215028[i] != func_0251A8(slot, -1)) {
                    func_0B7648(i);
                }
                func_0B6FF8(i, func_0247F0(slot, -1));
                D_00214F30[i] = 1;
            } else {
                func_0B6FF8(i, 1.0f);
                D_00214F30[i] = 2;
            }
        }
    }
    D_00215020[i] = slot;
    D_00215028[i] = func_0251A8(slot, -1);
}
