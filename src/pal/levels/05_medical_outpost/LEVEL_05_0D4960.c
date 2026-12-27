/* RAC5 role
 * Symbol: func_0D4960
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0B8A08 draws D_00318EC8 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0D57B0
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_0ACCC8(int, struct R *, float);
extern int func_0A6C40(struct R *);
extern int func_12DE28(int);
extern void func_0A8D50(short, short, int);
extern void func_0B8A08(char *);
extern void func_0A7E80(short, short, int);
extern void func_0A9460(short, short, int);

extern char D_00318EC8[];

void func_0D4960(void)
{
    struct R r;
    short a;

    func_0ACCC8(0x218, &r, 0.0f);
    a = func_0A6C40(&r);
    func_0A8D50(a, r.h0C, func_12DE28(0x167F));
    func_0B8A08(D_00318EC8);
    func_0ACCC8(0x2E9, &r, 0.0f);
    func_0A7E80(r.h00, r.h0C, func_12DE28(0x1654));
    func_0ACCC8(0x2EB, &r, 0.0f);
    func_0A9460(r.h08, r.h0C, func_12DE28(0x15FB));
}
