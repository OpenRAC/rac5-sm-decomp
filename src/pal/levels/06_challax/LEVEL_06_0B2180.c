/* RAC5 role
 * Symbol: func_0B2180
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0B2488 draws the same D_001EB730 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B2E28
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_001EB6D8[];
extern Rec D_001EB730[];
extern float D_001EB7A0[];
extern float D_001EB7A8[];

extern void func_0B1A80(int index, int input);
extern void func_0B1C50(Rec *r);

void func_0B2180(int index)
{
    Rec *r;

    if (D_001EB6D8[index] == 0) {
        func_0B1A80(index, 2);
    }
    func_0B1C50(&D_001EB730[index]);
    if (D_001EB7A8[index] >= 0.0f) {
        D_001EB7A0[index] = D_001EB7A0[index] + D_001EB730[index].f24;
        if (D_001EB7A0[index] > 1.0f) {
            D_001EB7A0[index] = 1.0f;
        }
    }
    r = &D_001EB730[index];
    r->f00 = r->f0C;
}
