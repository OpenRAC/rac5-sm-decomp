/* RAC5 role
 * Symbol: func_0C9090
 * Name: BuildUnlockList
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Builds 25 rows, giving unlocked entries their own numbers and labels.
 *   Locked entries share number 26 and use text 0x16F7 for each hidden field.
 * Evidence: func_025960 checks a bit for each D_001F1BD0 entry. func_025B30 can reveal
 *   the second label even while the entry is locked.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C9E68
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
extern G D_00319558;
extern int D_001F1CFC;
extern E D_001F1BD0[];
extern int func_0B4418(G *g, int a, int b, int c);
extern void func_0A8ED8(int a, R4 *r, float f);
extern int func_0B4790(G *g, int a, int b, int c, int d);
extern int func_0B4778(G *g, int a, unsigned b);
extern int func_0B4298(char *object, int first, int second);
extern int func_025960(int a, int b);
extern int func_025B30(int a);
extern int func_0B4378(G *g, int a, int b);
extern int func_128B80(int a);
extern int func_0B4B40(G *g, int a, int b, int c, int d, int e, int f, int h, unsigned s);
extern int func_0B4510(G *g);
extern void func_0C9268(void);

void func_0C9090(void)
{

    R4 r;
    E *e;
    unsigned i;
    int t;

    func_0B4418(&D_00319558, D_001F1CFC, 0x20800, 0);
    func_0A8ED8(0x26D, &r, 0.0f);
    func_0B4790(&D_00319558, r.a, r.b, r.c, r.d);
    func_0B4778(&D_00319558, 0x26B, 0xFFFFFFFFu);
    func_0B4298(&D_00319558, 0x40602020u, 0xFFB07050u);
    for (i = 0; i < 25; i++) {
        e = &D_001F1BD0[i];
        if (func_025960((e->w >> 3) + 0x77, e->w & 7)) {
            func_0B4378(&D_00319558, 1, 1);
            func_0B4B40(&D_00319558, func_128B80(e->h4), 0, e->h6, e->h8, i + 1, 1, 0, 0xFFFFFFFFu);
        } else {
            t = func_025B30(e->b0A) ? e->h8 : 0x16F7;
            func_0B4378(&D_00319558, 1, 1);
            func_0B4B40(&D_00319558, func_128B80(e->h4), 0, 0x16F7, t, 0x1A, 1, 0, 0xFFFFFFFFu);
        }
    }
    D_00319558.flags |= 0x14;
    func_0B4510(&D_00319558);
    func_0C9268();
}