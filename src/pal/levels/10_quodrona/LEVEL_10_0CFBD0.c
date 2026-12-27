/* RAC5 role
 * Symbol: func_0CFBD0
 * Name: BuildUnlockList
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Builds 25 rows, giving unlocked entries their own numbers and labels.
 *   Locked entries share number 26 and use text 0x16F7 for each hidden field.
 * Evidence: func_026D90 checks a bit for each D_0020BCD0 entry. func_026F60 can reveal
 *   the second label even while the entry is locked.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D09B8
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
extern G D_00335BD8;
extern int D_0020BDFC;
extern E D_0020BCD0[];
extern int func_0BAE60(G *g, int a, int b, int c);
extern void func_0AF820(int a, R4 *r, float f);
extern int func_0BB1D8(G *g, int a, int b, int c, int d);
extern int func_0BB1C0(G *g, int a, unsigned b);
extern int func_0BACE0(char *object, int first, int second);
extern int func_026D90(int a, int b);
extern int func_026F60(int a);
extern int func_0BADC0(G *g, int a, int b);
extern int func_130310(int a);
extern int func_0BB588(G *g, int a, int b, int c, int d, int e, int f, int h, unsigned s);
extern int func_0BAF58(G *g);
extern void func_0CFDA8(void);

void func_0CFBD0(void)
{

    R4 r;
    E *e;
    unsigned i;
    int t;

    func_0BAE60(&D_00335BD8, D_0020BDFC, 0x20800, 0);
    func_0AF820(0x26D, &r, 0.0f);
    func_0BB1D8(&D_00335BD8, r.a, r.b, r.c, r.d);
    func_0BB1C0(&D_00335BD8, 0x26B, 0xFFFFFFFFu);
    func_0BACE0(&D_00335BD8, 0x40602020u, 0xFFB07050u);
    for (i = 0; i < 25; i++) {
        e = &D_0020BCD0[i];
        if (func_026D90((e->w >> 3) + 0x77, e->w & 7)) {
            func_0BADC0(&D_00335BD8, 1, 1);
            func_0BB588(&D_00335BD8, func_130310(e->h4), 0, e->h6, e->h8, i + 1, 1, 0, 0xFFFFFFFFu);
        } else {
            t = func_026F60(e->b0A) ? e->h8 : 0x16F7;
            func_0BADC0(&D_00335BD8, 1, 1);
            func_0BB588(&D_00335BD8, func_130310(e->h4), 0, 0x16F7, t, 0x1A, 1, 0, 0xFFFFFFFFu);
        }
    }
    D_00335BD8.flags |= 0x14;
    func_0BAF58(&D_00335BD8);
    func_0CFDA8();
}