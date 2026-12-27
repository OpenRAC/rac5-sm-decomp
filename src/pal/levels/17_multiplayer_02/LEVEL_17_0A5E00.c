/* RAC5 role
 * Symbol: func_0A5E00
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0A6108 draws the same D_0019DEB0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A6A50
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_0019DE58[];
extern Rec D_0019DEB0[];
extern float D_0019DF20[];
extern float D_0019DF28[];

extern void func_0A5710(int index, int input);
extern void func_0A58B8(Rec *r);

void func_0A5E00(int index)
{
    Rec *r;

    if (D_0019DE58[index] == 0) {
        func_0A5710(index, 2);
    }
    func_0A58B8(&D_0019DEB0[index]);
    if (D_0019DF28[index] >= 0.0f) {
        D_0019DF20[index] = D_0019DF20[index] + D_0019DEB0[index].f24;
        if (D_0019DF20[index] > 1.0f) {
            D_0019DF20[index] = 1.0f;
        }
    }
    r = &D_0019DEB0[index];
    r->f00 = r->f0C;
}
