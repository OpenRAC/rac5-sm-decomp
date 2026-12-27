/* RAC5 role
 * Symbol: func_0BBA78
 * Name: DrawUnlockRequirements
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the unlock list with text 0x16EC above both columns, control hints
 *   and a marker beside the requirement heading 0x16FF.
 * Evidence: func_0A94B0 draws the rows built by func_0BBCD0 in D_0027A068. func_110EC8
 *   draws marker zero in rectangle 0x1BD.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0BC7D8
 */
typedef struct {
    short f0;
    char pad0[8 - 2];
    short f8;
    char pad1[0xC - 0xA];
    short fC;
    char pad2[2];
} Loc;

extern void func_09D198(int id, unsigned v, float f);
extern void func_09CDF8(int id, Loc *l, float f);
extern int func_096D10(Loc *l);
extern int func_10F330(int id);
extern void func_098E80(short a, short b, int c);
extern void func_099590(short a, short b, int c);
extern void func_097FB0(short a, short b, int c);
extern void func_097370(int a);
extern void func_0A94B0(void *p);
extern void func_097360(unsigned a);
extern void func_110EC8(int a, Loc *l, unsigned b);
extern char D_0027A068[];

void func_0BBA78(void)
{
    Loc l;

    func_09D198(0x2D, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x1BB, &l, 0.0f);
    func_098E80(func_096D10(&l), l.fC, func_10F330(0x16EC));
    func_09CDF8(0x1BE, &l, 0.0f);
    func_099590(l.f8, l.fC, func_10F330(0x15FB));
    func_09CDF8(0x1B7, &l, 0.0f);
    func_097FB0(l.f0, l.fC, func_10F330(0x164C));
    func_097370(0);
    func_0A94B0(D_0027A068);
    func_097370(1);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x1B6, &l, 0.0f);
    func_098E80(func_096D10(&l), l.fC, func_10F330(0x16EC));
    func_09CDF8(0x1BC, &l, 0.0f);
    func_098E80(func_096D10(&l), l.fC, func_10F330(0x16FF));
    func_09CDF8(0x1BD, &l, 0.0f);
    func_110EC8(0, &l, 0xFFFFFFFF);
}
