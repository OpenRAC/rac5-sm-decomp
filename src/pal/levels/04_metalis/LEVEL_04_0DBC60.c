/* RAC5 role
 * Symbol: func_0DBC60
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0BFC40 draws D_00347808 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0DCAC0
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_0B3958(int, struct R *, float);
extern int func_0AD890(struct R *);
extern int func_13E930(int);
extern void func_0AF9E0(short, short, int);
extern void func_0BFC40(char *);
extern void func_0AEB10(short, short, int);
extern void func_0B00F0(short, short, int);

extern char D_00347808[];

void func_0DBC60(void)
{
    struct R r;
    short a;

    func_0B3958(0x218, &r, 0.0f);
    a = func_0AD890(&r);
    func_0AF9E0(a, r.h0C, func_13E930(0x167F));
    func_0BFC40(D_00347808);
    func_0B3958(0x2E9, &r, 0.0f);
    func_0AEB10(r.h00, r.h0C, func_13E930(0x1654));
    func_0B3958(0x2EB, &r, 0.0f);
    func_0B00F0(r.h08, r.h0C, func_13E930(0x15FB));
}
