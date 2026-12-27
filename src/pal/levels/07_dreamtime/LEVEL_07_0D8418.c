/* RAC5 role
 * Symbol: func_0D8418
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0BC4C0 draws D_00342908 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D9278
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_0B0708(int, struct R *, float);
extern int func_0AA680(struct R *);
extern int func_1354B0(int);
extern void func_0AC790(short, short, int);
extern void func_0BC4C0(char *);
extern void func_0AB8C0(short, short, int);
extern void func_0ACEA0(short, short, int);

extern char D_00342908[];

void func_0D8418(void)
{
    struct R r;
    short a;

    func_0B0708(0x218, &r, 0.0f);
    a = func_0AA680(&r);
    func_0AC790(a, r.h0C, func_1354B0(0x167F));
    func_0BC4C0(D_00342908);
    func_0B0708(0x2E9, &r, 0.0f);
    func_0AB8C0(r.h00, r.h0C, func_1354B0(0x1654));
    func_0B0708(0x2EB, &r, 0.0f);
    func_0ACEA0(r.h08, r.h0C, func_1354B0(0x15FB));
}
