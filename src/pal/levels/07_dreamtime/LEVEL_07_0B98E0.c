/* RAC5 role
 * Symbol: func_0B98E0
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0B9BE8 draws the same D_00210B30 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0BA598
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_00210AD8[];
extern Rec D_00210B30[];
extern float D_00210BA0[];
extern float D_00210BA8[];

extern void func_0B9210(int index, int input);
extern void func_0B93B0(Rec *r);

void func_0B98E0(int index)
{
    Rec *r;

    if (D_00210AD8[index] == 0) {
        func_0B9210(index, 2);
    }
    func_0B93B0(&D_00210B30[index]);
    if (D_00210BA8[index] >= 0.0f) {
        D_00210BA0[index] = D_00210BA0[index] + D_00210B30[index].f24;
        if (D_00210BA0[index] > 1.0f) {
            D_00210BA0[index] = 1.0f;
        }
    }
    r = &D_00210B30[index];
    r->f00 = r->f0C;
}
