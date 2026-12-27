/* RAC5 role
 * Symbol: func_0DCD48
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0C0D70 draws D_00344508 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0DDBA8
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_0B5018(int, struct R *, float);
extern int func_0AEF90(struct R *);
extern int func_138860(int);
extern void func_0B10A0(short, short, int);
extern void func_0C0D70(char *);
extern void func_0B01D0(short, short, int);
extern void func_0B17B0(short, short, int);

extern char D_00344508[];

void func_0DCD48(void)
{
    struct R r;
    short a;

    func_0B5018(0x218, &r, 0.0f);
    a = func_0AEF90(&r);
    func_0B10A0(a, r.h0C, func_138860(0x167F));
    func_0C0D70(D_00344508);
    func_0B5018(0x2E9, &r, 0.0f);
    func_0B01D0(r.h00, r.h0C, func_138860(0x1654));
    func_0B5018(0x2EB, &r, 0.0f);
    func_0B17B0(r.h08, r.h0C, func_138860(0x15FB));
}
