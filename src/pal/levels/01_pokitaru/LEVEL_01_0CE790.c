/* RAC5 role
 * Symbol: func_0CE790
 * Name: BuildUnlockList
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Builds 25 rows, giving unlocked entries their own numbers and labels.
 *   Locked entries share number 26 and use text 0x16F7 for each hidden field.
 * Evidence: func_0274B0 checks a bit for each D_00202CD0 entry. func_027680 can reveal
 *   the second label even while the entry is locked.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0CF578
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
extern G D_0032C7D8;
extern int D_00202DFC;
extern E D_00202CD0[];
extern int func_0B9B18(G *g, int a, int b, int c);
extern void func_0AE708(int a, R4 *r, float f);
extern int func_0B9E90(G *g, int a, int b, int c, int d);
extern int func_0B9E78(G *g, int a, unsigned b);
extern int func_0B9998(char *object, int first, int second);
extern int func_0274B0(int a, int b);
extern int func_027680(int a);
extern int func_0B9A78(G *g, int a, int b);
extern int func_1324B0(int a);
extern int func_0BA240(G *g, int a, int b, int c, int d, int e, int f, int h, unsigned s);
extern int func_0B9C10(G *g);
extern void func_0CE968(void);

void func_0CE790(void)
{

    R4 r;
    E *e;
    unsigned i;
    int t;

    func_0B9B18(&D_0032C7D8, D_00202DFC, 0x20800, 0);
    func_0AE708(0x26D, &r, 0.0f);
    func_0B9E90(&D_0032C7D8, r.a, r.b, r.c, r.d);
    func_0B9E78(&D_0032C7D8, 0x26B, 0xFFFFFFFFu);
    func_0B9998(&D_0032C7D8, 0x40602020u, 0xFFB07050u);
    for (i = 0; i < 25; i++) {
        e = &D_00202CD0[i];
        if (func_0274B0((e->w >> 3) + 0x77, e->w & 7)) {
            func_0B9A78(&D_0032C7D8, 1, 1);
            func_0BA240(&D_0032C7D8, func_1324B0(e->h4), 0, e->h6, e->h8, i + 1, 1, 0, 0xFFFFFFFFu);
        } else {
            t = func_027680(e->b0A) ? e->h8 : 0x16F7;
            func_0B9A78(&D_0032C7D8, 1, 1);
            func_0BA240(&D_0032C7D8, func_1324B0(e->h4), 0, 0x16F7, t, 0x1A, 1, 0, 0xFFFFFFFFu);
        }
    }
    D_0032C7D8.flags |= 0x14;
    func_0B9C10(&D_0032C7D8);
    func_0CE968();
}