/* RAC5 role
 * Symbol: func_0C48F8
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0A8908 draws D_00282BC8 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C56E8
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_09CD18(int, struct R *, float);
extern int func_096C90(struct R *);
extern int func_109980(int);
extern void func_098DA0(short, short, int);
extern void func_0A8908(char *);
extern void func_097ED0(short, short, int);
extern void func_0994B0(short, short, int);

extern char D_00282BC8[];

void func_0C48F8(void)
{
    struct R r;
    short a;

    func_09CD18(0x218, &r, 0.0f);
    a = func_096C90(&r);
    func_098DA0(a, r.h0C, func_109980(0x167F));
    func_0A8908(D_00282BC8);
    func_09CD18(0x2E9, &r, 0.0f);
    func_097ED0(r.h00, r.h0C, func_109980(0x1654));
    func_09CD18(0x2EB, &r, 0.0f);
    func_0994B0(r.h08, r.h0C, func_109980(0x15FB));
}
