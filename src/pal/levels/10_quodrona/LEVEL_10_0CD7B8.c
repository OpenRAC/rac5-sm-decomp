/* RAC5 role
 * Symbol: func_0CD7B8
 * Name: DrawUnlockRequirements
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the unlock list with text 0x16EC above both columns, control hints
 *   and a marker beside the requirement heading 0x16FF.
 * Evidence: func_0BB7A8 draws the rows built by func_0CDA10 in D_00335418. func_131FD8
 *   draws marker zero in rectangle 0x1BD.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CE5A8
 */
typedef struct {
    short f0;
    char pad0[8 - 2];
    short f8;
    char pad1[0xC - 0xA];
    short fC;
    char pad2[2];
} Loc;

extern void func_0AFBC0(int id, unsigned v, float f);
extern void func_0AF820(int id, Loc *l, float f);
extern int func_0A9798(Loc *l);
extern int func_130310(int id);
extern void func_0AB8A8(short a, short b, int c);
extern void func_0ABFB8(short a, short b, int c);
extern void func_0AA9D8(short a, short b, int c);
extern void func_0A9DC8(int a);
extern void func_0BB7A8(void *p);
extern void func_0A9DB8(unsigned a);
extern void func_131FD8(int a, Loc *l, unsigned b);
extern char D_00335418[];

void func_0CD7B8(void)
{
    Loc l;

    func_0AFBC0(0x2D, 0xFFFFFFFF, 0.0f);
    func_0AF820(0x1BB, &l, 0.0f);
    func_0AB8A8(func_0A9798(&l), l.fC, func_130310(0x16EC));
    func_0AF820(0x1BE, &l, 0.0f);
    func_0ABFB8(l.f8, l.fC, func_130310(0x15FB));
    func_0AF820(0x1B7, &l, 0.0f);
    func_0AA9D8(l.f0, l.fC, func_130310(0x164C));
    func_0A9DC8(0);
    func_0BB7A8(D_00335418);
    func_0A9DC8(1);
    func_0A9DB8(0xFFFFFFFF);
    func_0AF820(0x1B6, &l, 0.0f);
    func_0AB8A8(func_0A9798(&l), l.fC, func_130310(0x16EC));
    func_0AF820(0x1BC, &l, 0.0f);
    func_0AB8A8(func_0A9798(&l), l.fC, func_130310(0x16FF));
    func_0AF820(0x1BD, &l, 0.0f);
    func_131FD8(0, &l, 0xFFFFFFFF);
}
