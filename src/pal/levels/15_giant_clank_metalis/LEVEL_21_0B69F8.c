/* RAC5 role
 * Symbol: func_0B69F8
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_09AAA8 draws D_00244848 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0B77A8
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_08EFD0(int, struct R *, float);
extern int func_088F48(struct R *);
extern int func_0F1378(int);
extern void func_08B058(short, short, int);
extern void func_09AAA8(char *);
extern void func_08A188(short, short, int);
extern void func_08B768(short, short, int);

extern char D_00244848[];

void func_0B69F8(void)
{
    struct R r;
    short a;

    func_08EFD0(0x218, &r, 0.0f);
    a = func_088F48(&r);
    func_08B058(a, r.h0C, func_0F1378(0x167F));
    func_09AAA8(D_00244848);
    func_08EFD0(0x2E9, &r, 0.0f);
    func_08A188(r.h00, r.h0C, func_0F1378(0x1654));
    func_08EFD0(0x2EB, &r, 0.0f);
    func_08B768(r.h08, r.h0C, func_0F1378(0x15FB));
}
