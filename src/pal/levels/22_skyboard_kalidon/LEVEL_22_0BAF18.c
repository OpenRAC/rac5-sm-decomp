/* RAC5 role
 * Symbol: func_0BAF18
 * Name: HandleShopPageInput
 * Kind: inferred
 * Subsystem: Frontend / Shop
 * Confidence: medium
 * Behavior: Handles the input of a shop page. While no question is open, the
 *   shoulder buttons turn the shown object by a fixed step and wrap the angle
 *   to one turn, two buttons leave the page, and the confirm button refuses
 *   the entry when it is already owned or costs more than the player has, or
 *   opens the confirmation. While the question is open, answer 1 pays the
 *   price and unlocks the entry and answer 2 cancels. The page is then drawn.
 * Evidence: func_022CD8 is compared with the price field of the record in
 *   D_00171690, func_022CF8 receives that price after the first answer,
 *   func_021E40 and func_021E60 test and set a flag numbered by the same
 *   record, and D_00162018 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0BBC98
 */

/* LEVEL_22.REL:0x0BBC98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f0;
    unsigned int price;
    int f8;
    unsigned char fC;
    char padD[3];
} Rec;

typedef struct {
    int text;
    char pad4[0xCC];
    int idx;
} Sel;

extern int D_00161FD4;
extern float D_00162018;
extern Rec D_00171690[];
extern char D_00281CD8[];
extern char D_00281D80[];

extern unsigned int func_079438(int a);
extern int func_0793E0(int a);
extern int func_0A4570(int a);
extern int func_0AAFD0(void);
extern void func_016E40(int a, int b);
extern Sel *func_0A88B0(char *p);
extern unsigned int func_022CD8(void);
extern int func_022CF8(unsigned int value);
extern unsigned int func_021E40(int index, unsigned int bit);
extern void func_021E10(int index, unsigned char set, unsigned char clear);
extern void func_021E60(int index, unsigned char value, unsigned char bit);
extern void func_0BBA40(void);
extern char *func_109980(int a);
extern unsigned int func_0C4F98(void);
extern void func_0C5490(int mode, const char *text, const char *first, const char *second);
extern int func_0A7B50(char *a, int b);
extern void func_0BC3A0(void);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ float WrapRange(float *p, float min, float max)
{
    float a = *p;

    if (a < min) {
        a = *p = max - (min - a);
    } else if (a > max) {
        a = *p = (a - max) + min;
    }
    return a;
}

void func_0BAF18(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_00161FD4 == 0) {
        pressed = func_079438(0x6B10);
        held = func_0793E0(0x6B10);
        if (pressed & 8) {
            func_0A4570(0);
            func_016E40(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0A4570(0);
            if (func_0AAFD0() == 0) {
                func_016E40(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_00162018 += (0.10000001f * STEP);
            WrapRange(&D_00162018, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_00162018 -= (0.10000001f * STEP);
            WrapRange(&D_00162018, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0A88B0(D_00281CD8);
            r = &D_00171690[sel->idx];
            money = func_022CD8();
            if (func_021E40(0x9A, r->fC) != 0) {
                func_021E10(0x9B, r->fC, 0xFF);
                func_0BBA40();
                func_0A4570(0xB);
            } else if (money < r->price) {
                func_0A4570(0xC);
            } else {
                D_00161FD4 = 1;
                func_0A88B0(D_00281CD8);
            }
            sprintf(D_00281D80, func_109980(0x1628), func_109980(sel->text));
        } else {
            func_0A7B50(D_00281CD8, pressed);
        }
    } else if (D_00161FD4 == 1) {
        func_0C5490(3, D_00281D80, func_109980(0x173B), func_109980(0x164A));
        answer = func_0C4F98();
        if (answer == 1) {
            bought = &D_00171690[func_0A88B0(D_00281CD8)->idx];
            func_022CD8();
            func_022CF8(bought->price);
            func_021E60(0x9A, 1, bought->fC);
            func_0BBA40();
            func_0A4570(1);
            D_00161FD4 = 0;
        } else if (answer == 2) {
            func_0A4570(7);
            D_00161FD4 = 0;
        }
    }
    func_0BC3A0();
}
