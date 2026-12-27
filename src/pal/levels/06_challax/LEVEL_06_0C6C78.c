/* RAC5 role
 * Symbol: func_0C6C78
 * Name: DrawUnlockRequirements
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the unlock list with text 0x16EC above both columns, control hints
 *   and a marker beside the requirement heading 0x16FF.
 * Evidence: func_0B4D60 draws the rows built by func_0C6ED0 in D_00318D98. func_12A828
 *   draws marker zero in rectangle 0x1BD.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C7A58
 */
typedef struct {
    short f0;
    char pad0[8 - 2];
    short f8;
    char pad1[0xC - 0xA];
    short fC;
    char pad2[2];
} Loc;

extern void func_0A9278(int id, unsigned v, float f);
extern void func_0A8ED8(int id, Loc *l, float f);
extern int func_0A2E50(Loc *l);
extern int func_128B80(int id);
extern void func_0A4F60(short a, short b, int c);
extern void func_0A5670(short a, short b, int c);
extern void func_0A4090(short a, short b, int c);
extern void func_0A3480(int a);
extern void func_0B4D60(void *p);
extern void func_0A3470(unsigned a);
extern void func_12A828(int a, Loc *l, unsigned b);
extern char D_00318D98[];

void func_0C6C78(void)
{
    Loc l;

    func_0A9278(0x2D, 0xFFFFFFFF, 0.0f);
    func_0A8ED8(0x1BB, &l, 0.0f);
    func_0A4F60(func_0A2E50(&l), l.fC, func_128B80(0x16EC));
    func_0A8ED8(0x1BE, &l, 0.0f);
    func_0A5670(l.f8, l.fC, func_128B80(0x15FB));
    func_0A8ED8(0x1B7, &l, 0.0f);
    func_0A4090(l.f0, l.fC, func_128B80(0x164C));
    func_0A3480(0);
    func_0B4D60(D_00318D98);
    func_0A3480(1);
    func_0A3470(0xFFFFFFFF);
    func_0A8ED8(0x1B6, &l, 0.0f);
    func_0A4F60(func_0A2E50(&l), l.fC, func_128B80(0x16EC));
    func_0A8ED8(0x1BC, &l, 0.0f);
    func_0A4F60(func_0A2E50(&l), l.fC, func_128B80(0x16FF));
    func_0A8ED8(0x1BD, &l, 0.0f);
    func_12A828(0, &l, 0xFFFFFFFF);
}
