/* RAC5 role
 * Symbol: func_0A6198
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0A64A0 draws the same D_001ABA30 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A6DE8
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_001AB9D8[];
extern Rec D_001ABA30[];
extern float D_001ABAA0[];
extern float D_001ABAA8[];

extern void func_0A5AA8(int index, int input);
extern void func_0A5C50(Rec *r);

void func_0A6198(int index)
{
    Rec *r;

    if (D_001AB9D8[index] == 0) {
        func_0A5AA8(index, 2);
    }
    func_0A5C50(&D_001ABA30[index]);
    if (D_001ABAA8[index] >= 0.0f) {
        D_001ABAA0[index] = D_001ABAA0[index] + D_001ABA30[index].f24;
        if (D_001ABAA0[index] > 1.0f) {
            D_001ABAA0[index] = 1.0f;
        }
    }
    r = &D_001ABA30[index];
    r->f00 = r->f0C;
}
