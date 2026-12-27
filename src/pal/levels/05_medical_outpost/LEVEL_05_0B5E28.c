/* RAC5 role
 * Symbol: func_0B5E28
 * Name: UpdateGadgetPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: high
 * Behavior: Requests state 2 when the slot flag is clear and advances the panel fade.
 *   While enabled, raises the secondary blend by the slot step up to one.
 * Evidence: func_0B6130 draws the same D_001EBBB0 slot. The purpose of the separate
 *   blend is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B6AD0
 */
typedef struct {
    int f00;
    char pad04[8];
    int f0C;
    char pad10[0x14];
    float f24;
    char pad28[0x10];
} Rec;

extern int D_001EBB58[];
extern Rec D_001EBBB0[];
extern float D_001EBC20[];
extern float D_001EBC28[];

extern void func_0B5758(int index, int input);
extern void func_0B58F8(Rec *r);

void func_0B5E28(int index)
{
    Rec *r;

    if (D_001EBB58[index] == 0) {
        func_0B5758(index, 2);
    }
    func_0B58F8(&D_001EBBB0[index]);
    if (D_001EBC28[index] >= 0.0f) {
        D_001EBC20[index] = D_001EBC20[index] + D_001EBBB0[index].f24;
        if (D_001EBC20[index] > 1.0f) {
            D_001EBC20[index] = 1.0f;
        }
    }
    r = &D_001EBBB0[index];
    r->f00 = r->f0C;
}
