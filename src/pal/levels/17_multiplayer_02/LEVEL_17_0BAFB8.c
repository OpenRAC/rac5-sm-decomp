/* RAC5 role
 * Symbol: func_0BAFB8
 * Name: DrawUnlockRequirements
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the unlock list with text 0x16EC above both columns, control hints
 *   and a marker beside the requirement heading 0x16FF.
 * Evidence: func_0A89F0 draws the rows built by func_0BB210 in D_0026B368. func_110440
 *   draws marker zero in rectangle 0x1BD.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0BBD18
 */
typedef struct {
    short f0;
    char pad0[8 - 2];
    short f8;
    char pad1[0xC - 0xA];
    short fC;
    char pad2[2];
} Loc;

extern void func_09C690(int id, unsigned v, float f);
extern void func_09C2F0(int id, Loc *l, float f);
extern int func_096208(Loc *l);
extern int func_10E8A8(int id);
extern void func_098378(short a, short b, int c);
extern void func_098A88(short a, short b, int c);
extern void func_0974A8(short a, short b, int c);
extern void func_096868(int a);
extern void func_0A89F0(void *p);
extern void func_096858(unsigned a);
extern void func_110440(int a, Loc *l, unsigned b);
extern char D_0026B368[];

void func_0BAFB8(void)
{
    Loc l;

    func_09C690(0x2D, 0xFFFFFFFF, 0.0f);
    func_09C2F0(0x1BB, &l, 0.0f);
    func_098378(func_096208(&l), l.fC, func_10E8A8(0x16EC));
    func_09C2F0(0x1BE, &l, 0.0f);
    func_098A88(l.f8, l.fC, func_10E8A8(0x15FB));
    func_09C2F0(0x1B7, &l, 0.0f);
    func_0974A8(l.f0, l.fC, func_10E8A8(0x164C));
    func_096868(0);
    func_0A89F0(D_0026B368);
    func_096868(1);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x1B6, &l, 0.0f);
    func_098378(func_096208(&l), l.fC, func_10E8A8(0x16EC));
    func_09C2F0(0x1BC, &l, 0.0f);
    func_098378(func_096208(&l), l.fC, func_10E8A8(0x16FF));
    func_09C2F0(0x1BD, &l, 0.0f);
    func_110440(0, &l, 0xFFFFFFFF);
}
