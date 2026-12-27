/* RAC5 role
 * Symbol: func_0B7668
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0B7970 draws the same D_00214EB0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B8320
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_00214E58[];
extern Rec D_00214EB0[];
extern float D_00214F20[];
extern float D_00214F28[];

extern void func_0B6F98(int index, int input);
extern void func_0B7138(Rec *r);

void func_0B7668(int index)
{
    Rec *r;

    if (D_00214E58[index] == 0) {
        func_0B6F98(index, 2);
    }
    func_0B7138(&D_00214EB0[index]);
    if (D_00214F28[index] >= 0.0f) {
        D_00214F20[index] = D_00214F20[index] + D_00214EB0[index].f24;
        if (D_00214F20[index] > 1.0f) {
            D_00214F20[index] = 1.0f;
        }
    }
    r = &D_00214EB0[index];
    r->f00 = r->f0C;
}
