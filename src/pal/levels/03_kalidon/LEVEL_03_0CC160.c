/* RAC5 role
 * Symbol: func_0CC160
 * Name: DrawUnlockRequirements
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the unlock list with text 0x16EC above both columns, control hints
 *   and a marker beside the requirement heading 0x16FF.
 * Evidence: func_0BA248 draws the rows built by func_0CC3B8 in D_00346E98. func_132520
 *   draws marker zero in rectangle 0x1BD.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0CCF50
 */
typedef struct {
    short f0;
    char pad0[8 - 2];
    short f8;
    char pad1[0xC - 0xA];
    short fC;
    char pad2[2];
} Loc;

extern void func_0AE828(int id, unsigned v, float f);
extern void func_0AE488(int id, Loc *l, float f);
extern int func_0A8400(Loc *l);
extern int func_130878(int id);
extern void func_0AA510(short a, short b, int c);
extern void func_0AAC20(short a, short b, int c);
extern void func_0A9640(short a, short b, int c);
extern void func_0A8A30(int a);
extern void func_0BA248(void *p);
extern void func_0A8A20(unsigned a);
extern void func_132520(int a, Loc *l, unsigned b);
extern char D_00346E98[];

void func_0CC160(void)
{
    Loc l;

    func_0AE828(0x2D, 0xFFFFFFFF, 0.0f);
    func_0AE488(0x1BB, &l, 0.0f);
    func_0AA510(func_0A8400(&l), l.fC, func_130878(0x16EC));
    func_0AE488(0x1BE, &l, 0.0f);
    func_0AAC20(l.f8, l.fC, func_130878(0x15FB));
    func_0AE488(0x1B7, &l, 0.0f);
    func_0A9640(l.f0, l.fC, func_130878(0x164C));
    func_0A8A30(0);
    func_0BA248(D_00346E98);
    func_0A8A30(1);
    func_0A8A20(0xFFFFFFFF);
    func_0AE488(0x1B6, &l, 0.0f);
    func_0AA510(func_0A8400(&l), l.fC, func_130878(0x16EC));
    func_0AE488(0x1BC, &l, 0.0f);
    func_0AA510(func_0A8400(&l), l.fC, func_130878(0x16FF));
    func_0AE488(0x1BD, &l, 0.0f);
    func_132520(0, &l, 0xFFFFFFFF);
}
