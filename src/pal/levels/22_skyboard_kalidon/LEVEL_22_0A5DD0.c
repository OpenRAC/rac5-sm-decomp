/* RAC5 role
 * Symbol: func_0A5DD0
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0A60D8 draws the same D_0015BBB0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A6A18
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_0015BB58[];
extern Rec D_0015BBB0[];
extern float D_0015BC20[];
extern float D_0015BC28[];

extern void func_0A5700(int index, int input);
extern void func_0A58A0(Rec *r);

void func_0A5DD0(int index)
{
    Rec *r;

    if (D_0015BB58[index] == 0) {
        func_0A5700(index, 2);
    }
    func_0A58A0(&D_0015BBB0[index]);
    if (D_0015BC28[index] >= 0.0f) {
        D_0015BC20[index] = D_0015BC20[index] + D_0015BBB0[index].f24;
        if (D_0015BC20[index] > 1.0f) {
            D_0015BC20[index] = 1.0f;
        }
    }
    r = &D_0015BBB0[index];
    r->f00 = r->f0C;
}
