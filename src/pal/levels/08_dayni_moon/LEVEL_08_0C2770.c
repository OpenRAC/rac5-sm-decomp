/* RAC5 role
 * Symbol: func_0C2770
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0C2A78 draws the same D_002456F0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C3428
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_00245698[];
extern Rec D_002456F0[];
extern float D_00245760[];
extern float D_00245768[];

extern void func_0C20A0(int index, int input);
extern void func_0C2240(Rec *r);

void func_0C2770(int index)
{
    Rec *r;

    if (D_00245698[index] == 0) {
        func_0C20A0(index, 2);
    }
    func_0C2240(&D_002456F0[index]);
    if (D_00245768[index] >= 0.0f) {
        D_00245760[index] = D_00245760[index] + D_002456F0[index].f24;
        if (D_00245760[index] > 1.0f) {
            D_00245760[index] = 1.0f;
        }
    }
    r = &D_002456F0[index];
    r->f00 = r->f0C;
}
