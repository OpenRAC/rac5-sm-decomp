/* RAC5 role
 * Symbol: func_0AE648
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0AE950 draws the same D_001CFC30 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AF290
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_001CFBD8[];
extern Rec D_001CFC30[];
extern float D_001CFCA0[];
extern float D_001CFCA8[];

extern void func_0ADF78(int index, int input);
extern void func_0AE118(Rec *r);

void func_0AE648(int index)
{
    Rec *r;

    if (D_001CFBD8[index] == 0) {
        func_0ADF78(index, 2);
    }
    func_0AE118(&D_001CFC30[index]);
    if (D_001CFCA8[index] >= 0.0f) {
        D_001CFCA0[index] = D_001CFCA0[index] + D_001CFC30[index].f24;
        if (D_001CFCA0[index] > 1.0f) {
            D_001CFCA0[index] = 1.0f;
        }
    }
    r = &D_001CFC30[index];
    r->f00 = r->f0C;
}
