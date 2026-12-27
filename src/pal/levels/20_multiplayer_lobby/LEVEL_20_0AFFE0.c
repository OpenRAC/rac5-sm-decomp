/* RAC5 role
 * Symbol: func_0AFFE0
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0939E0 draws D_0019E8C8 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0B0D40
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_0874F0(int, struct R *, float);
extern int func_081408(struct R *);
extern int func_0E2118(int);
extern void func_083578(short, short, int);
extern void func_0939E0(char *);
extern void func_0826A8(short, short, int);
extern void func_083C88(short, short, int);

extern char D_0019E8C8[];

void func_0AFFE0(void)
{
    struct R r;
    short a;

    func_0874F0(0x218, &r, 0.0f);
    a = func_081408(&r);
    func_083578(a, r.h0C, func_0E2118(0x167F));
    func_0939E0(D_0019E8C8);
    func_0874F0(0x2E9, &r, 0.0f);
    func_0826A8(r.h00, r.h0C, func_0E2118(0x1654));
    func_0874F0(0x2EB, &r, 0.0f);
    func_083C88(r.h08, r.h0C, func_0E2118(0x15FB));
}
