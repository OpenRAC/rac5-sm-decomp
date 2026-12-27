/* RAC5 role
 * Symbol: func_0D3668
 * Name: DrawPauseListHints
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Centers heading 0x167F above the pause list and draws control hint 0x1654
 *   and right-aligned footer 0x15FB.
 * Evidence: func_0B7710 draws D_00314788 between the heading and the two labels at
 *   rectangles 0x2E9 and 0x2EB.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D44C8
 */
struct R {
    short h00;
    char pad02[6];
    unsigned short h08;
    char pad0A[2];
    unsigned short h0C;
    char pad0E[2];
};

extern void func_0AB9B8(int, struct R *, float);
extern int func_0A5930(struct R *);
extern int func_12B448(int);
extern void func_0A7A40(short, short, int);
extern void func_0B7710(char *);
extern void func_0A6B70(short, short, int);
extern void func_0A8150(short, short, int);

extern char D_00314788[];

void func_0D3668(void)
{
    struct R r;
    short a;

    func_0AB9B8(0x218, &r, 0.0f);
    a = func_0A5930(&r);
    func_0A7A40(a, r.h0C, func_12B448(0x167F));
    func_0B7710(D_00314788);
    func_0AB9B8(0x2E9, &r, 0.0f);
    func_0A6B70(r.h00, r.h0C, func_12B448(0x1654));
    func_0AB9B8(0x2EB, &r, 0.0f);
    func_0A8150(r.h08, r.h0C, func_12B448(0x15FB));
}
