/* RAC5 role
 * Symbol: func_0D07F0
 * Name: BuildUnlockList
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Builds 25 rows, giving unlocked entries their own numbers and labels.
 *   Locked entries share number 26 and use text 0x16F7 for each hidden field.
 * Evidence: func_027810 checks a bit for each D_00216FD0 entry. func_0279E0 can reveal
 *   the second label even while the entry is locked.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D15D8
 */
typedef struct { char pad0[0x14]; unsigned flags; } G;
typedef struct { short a; char p1[2]; short b; char p2[2]; short c; char p3[2]; short d; char p4[2]; } R4;
typedef struct {
    int w;
    unsigned short h4;
    unsigned short h6;
    unsigned short h8;
    unsigned char b0A;
    char pad0B;
} E;
extern G D_003420D8;
extern int D_002170FC;
extern E D_00216FD0[];
extern int func_0BBB78(G *g, int a, int b, int c);
extern void func_0B0708(int a, R4 *r, float f);
extern int func_0BBEF0(G *g, int a, int b, int c, int d);
extern int func_0BBED8(G *g, int a, unsigned b);
extern int func_0BB9F8(char *object, int first, int second);
extern int func_027810(int a, int b);
extern int func_0279E0(int a);
extern int func_0BBAD8(G *g, int a, int b);
extern int func_1354B0(int a);
extern int func_0BC2A0(G *g, int a, int b, int c, int d, int e, int f, int h, unsigned s);
extern int func_0BBC70(G *g);
extern void func_0D09C8(void);

void func_0D07F0(void)
{

    R4 r;
    E *e;
    unsigned i;
    int t;

    func_0BBB78(&D_003420D8, D_002170FC, 0x20800, 0);
    func_0B0708(0x26D, &r, 0.0f);
    func_0BBEF0(&D_003420D8, r.a, r.b, r.c, r.d);
    func_0BBED8(&D_003420D8, 0x26B, 0xFFFFFFFFu);
    func_0BB9F8(&D_003420D8, 0x40602020u, 0xFFB07050u);
    for (i = 0; i < 25; i++) {
        e = &D_00216FD0[i];
        if (func_027810((e->w >> 3) + 0x77, e->w & 7)) {
            func_0BBAD8(&D_003420D8, 1, 1);
            func_0BC2A0(&D_003420D8, func_1354B0(e->h4), 0, e->h6, e->h8, i + 1, 1, 0, 0xFFFFFFFFu);
        } else {
            t = func_0279E0(e->b0A) ? e->h8 : 0x16F7;
            func_0BBAD8(&D_003420D8, 1, 1);
            func_0BC2A0(&D_003420D8, func_1354B0(e->h4), 0, 0x16F7, t, 0x1A, 1, 0, 0xFFFFFFFFu);
        }
    }
    D_003420D8.flags |= 0x14;
    func_0BBC70(&D_003420D8);
    func_0D09C8();
}