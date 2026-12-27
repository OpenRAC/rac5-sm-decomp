/* RAC5 role
 * Symbol: func_0D7718
 * Name: DrawMessageOverlay
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Draws the active overlay's screen fade, selected graphic and text box.
 *   Unless suppressed, adds a centered line at 0.9 scale with a vertical offset.
 * Evidence: func_0A6000 draws the fade and func_0AB280 draws the box. D_0021EDA8 shifts
 *   the last line relative to the entry rectangle.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0D8628
 */
typedef struct Ent { int a; int b; int c; int d; int e; int f; } Ent;
typedef struct L { char pad[0xC]; unsigned short h; char pad2[2]; } L;
extern int D_0021EDAC;
extern int D_0021EDCC;
extern Ent D_0021EDD0[];
extern int D_0021EDB4;
extern unsigned short D_0021EDA8;
extern int D_0021EDC0;
extern int D_00347FE0;
extern int D_00347FF8;
extern void func_0C9E00(int);
extern void func_0A6000(int *);
extern void func_0A8C00(int, int);
extern void func_0AE6B8(int, int, int, int, unsigned int, float);
extern void func_0A8A20(unsigned int);
extern void func_0AB280(int *);
extern void func_0AE488(int, L *, float);
extern int func_0A8400(L *);
extern void func_0AA7C8(int, int, int, float, float);
void func_0D7718(void)
{
    L l;
    float z;
    if (D_0021EDAC) {
        func_0C9E00(0x10);
        z = 0.0f;
        func_0A6000(&D_00347FE0);
        func_0A8C00(2, 0);
        func_0AE6B8(D_0021EDD0[D_0021EDCC].a, 0xEF, 0x87, D_0021EDD0[D_0021EDCC].b, 0xFFFFFFFF, z);
        func_0A8A20(0xFFFFFFFF);
        func_0AB280(&D_00347FF8);
        if (!D_0021EDB4) {
            func_0AE488(D_0021EDD0[D_0021EDCC].e, &l, z);
            func_0AA7C8((short)func_0A8400(&l), (short)(l.h + D_0021EDA8), D_0021EDC0, 0.9f, 0.9f);
        }
    }
}
