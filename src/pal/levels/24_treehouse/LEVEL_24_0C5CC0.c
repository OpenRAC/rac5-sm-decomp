/* RAC5 role
 * Symbol: func_0C5CC0
 * Name: DrawUnlockRequirements
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the unlock list with text 0x16EC above both columns, control hints
 *   and a marker beside the requirement heading 0x16FF.
 * Evidence: func_0B3CF0 draws the rows built by func_0C5F18 in D_002F7ED8. func_129C58
 *   draws marker zero in rectangle 0x1BD.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C6A50
 */
typedef struct {
    short f0;
    char pad0[8 - 2];
    short f8;
    char pad1[0xC - 0xA];
    short fC;
    char pad2[2];
} Loc;

extern void func_0A8320(int id, unsigned v, float f);
extern void func_0A7F80(int id, Loc *l, float f);
extern int func_0A1EF8(Loc *l);
extern int func_127FB0(int id);
extern void func_0A4008(short a, short b, int c);
extern void func_0A4718(short a, short b, int c);
extern void func_0A3138(short a, short b, int c);
extern void func_0A2528(int a);
extern void func_0B3CF0(void *p);
extern void func_0A2518(unsigned a);
extern void func_129C58(int a, Loc *l, unsigned b);
extern char D_002F7ED8[];

void func_0C5CC0(void)
{
    Loc l;

    func_0A8320(0x2D, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x1BB, &l, 0.0f);
    func_0A4008(func_0A1EF8(&l), l.fC, func_127FB0(0x16EC));
    func_0A7F80(0x1BE, &l, 0.0f);
    func_0A4718(l.f8, l.fC, func_127FB0(0x15FB));
    func_0A7F80(0x1B7, &l, 0.0f);
    func_0A3138(l.f0, l.fC, func_127FB0(0x164C));
    func_0A2528(0);
    func_0B3CF0(D_002F7ED8);
    func_0A2528(1);
    func_0A2518(0xFFFFFFFF);
    func_0A7F80(0x1B6, &l, 0.0f);
    func_0A4008(func_0A1EF8(&l), l.fC, func_127FB0(0x16EC));
    func_0A7F80(0x1BC, &l, 0.0f);
    func_0A4008(func_0A1EF8(&l), l.fC, func_127FB0(0x16FF));
    func_0A7F80(0x1BD, &l, 0.0f);
    func_129C58(0, &l, 0xFFFFFFFF);
}
