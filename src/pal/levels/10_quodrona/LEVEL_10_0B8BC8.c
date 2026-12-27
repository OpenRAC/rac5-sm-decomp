/* RAC5 role
 * Symbol: func_0B8BC8
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0B8ED0 draws the same D_00205830 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B9880
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_002057D8[];
extern Rec D_00205830[];
extern float D_002058A0[];
extern float D_002058A8[];

extern void func_0B8450(int index, int input);
extern void func_0B8698(Rec *r);

void func_0B8BC8(int index)
{
    Rec *r;

    if (D_002057D8[index] == 0) {
        func_0B8450(index, 2);
    }
    func_0B8698(&D_00205830[index]);
    if (D_002058A8[index] >= 0.0f) {
        D_002058A0[index] = D_002058A0[index] + D_00205830[index].f24;
        if (D_002058A0[index] > 1.0f) {
            D_002058A0[index] = 1.0f;
        }
    }
    r = &D_00205830[index];
    r->f00 = r->f0C;
}
