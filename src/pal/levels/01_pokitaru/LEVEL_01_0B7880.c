/* RAC5 role
 * Symbol: func_0B7880
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0B7B88 draws the same D_001FC830 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B8538
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_001FC7D8[];
extern Rec D_001FC830[];
extern float D_001FC8A0[];
extern float D_001FC8A8[];

extern void func_0B71B0(int index, int input);
extern void func_0B7350(Rec *r);

void func_0B7880(int index)
{
    Rec *r;

    if (D_001FC7D8[index] == 0) {
        func_0B71B0(index, 2);
    }
    func_0B7350(&D_001FC830[index]);
    if (D_001FC8A8[index] >= 0.0f) {
        D_001FC8A0[index] = D_001FC8A0[index] + D_001FC830[index].f24;
        if (D_001FC8A0[index] > 1.0f) {
            D_001FC8A0[index] = 1.0f;
        }
    }
    r = &D_001FC830[index];
    r->f00 = r->f0C;
}
