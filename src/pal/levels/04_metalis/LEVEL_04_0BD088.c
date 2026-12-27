/* RAC5 role
 * Symbol: func_0BD088
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0BD390 draws the same D_00215CF0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BDD40
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_00215C98[];
extern Rec D_00215CF0[];
extern float D_00215D60[];
extern float D_00215D68[];

extern void func_0BC9B8(int index, int input);
extern void func_0BCB58(Rec *r);

void func_0BD088(int index)
{
    Rec *r;

    if (D_00215C98[index] == 0) {
        func_0BC9B8(index, 2);
    }
    func_0BCB58(&D_00215CF0[index]);
    if (D_00215D68[index] >= 0.0f) {
        D_00215D60[index] = D_00215D60[index] + D_00215CF0[index].f24;
        if (D_00215D60[index] > 1.0f) {
            D_00215D60[index] = 1.0f;
        }
    }
    r = &D_00215CF0[index];
    r->f00 = r->f0C;
}
