/* RAC5 role
 * Symbol: func_0A68C0
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0A6BC8 draws the same D_001AA8B0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A7510
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_001AA858[];
extern Rec D_001AA8B0[];
extern float D_001AA920[];
extern float D_001AA928[];

extern void func_0A6230(int index, int input);
extern void func_0A6390(Rec *r);

void func_0A68C0(int index)
{
    Rec *r;

    if (D_001AA858[index] == 0) {
        func_0A6230(index, 2);
    }
    func_0A6390(&D_001AA8B0[index]);
    if (D_001AA928[index] >= 0.0f) {
        D_001AA920[index] = D_001AA920[index] + D_001AA8B0[index].f24;
        if (D_001AA920[index] > 1.0f) {
            D_001AA920[index] = 1.0f;
        }
    }
    r = &D_001AA8B0[index];
    r->f00 = r->f0C;
}
