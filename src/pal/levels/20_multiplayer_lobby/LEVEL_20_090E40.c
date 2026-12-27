/* RAC5 role
 * Symbol: func_090E40
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_091148 draws the same D_0010CF90 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x091A20
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_0010CF38[];
extern Rec D_0010CF90[];
extern float D_0010D000[];
extern float D_0010D008[];

extern void func_0907B0(int index, int input);
extern void func_090910(Rec *r);

void func_090E40(int index)
{
    Rec *r;

    if (D_0010CF38[index] == 0) {
        func_0907B0(index, 2);
    }
    func_090910(&D_0010CF90[index]);
    if (D_0010D008[index] >= 0.0f) {
        D_0010D000[index] = D_0010D000[index] + D_0010CF90[index].f24;
        if (D_0010D000[index] > 1.0f) {
            D_0010D000[index] = 1.0f;
        }
    }
    r = &D_0010CF90[index];
    r->f00 = r->f0C;
}
