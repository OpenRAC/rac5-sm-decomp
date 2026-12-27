/* RAC5 role
 * Symbol: func_0BB9A8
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
 * Evidence: func_025BB8 is compared with the price field of the record in
 *   D_001CA2D0, func_025BD8 receives that price after the first answer,
 *   func_024AF8 and func_024B18 test and set a flag numbered by the same
 *   record, and D_001B1CC8 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0BC708
 */

/* LEVEL_19.REL:0x0BC708 */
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

extern int D_001B1C84;
extern float D_001B1CC8;
extern Rec D_001CA2D0[];
extern char D_0027A318[];
extern char D_0027A3C0[];

extern unsigned int func_079AA0(int a);
extern int func_0799F0(int a);
extern int func_0A4928(int a);
extern int func_0AB880(void);
extern void func_018898(int a, int b);
extern Sel *func_0A8D30(char *p);
extern unsigned int func_025BB8(void);
extern int func_025BD8(unsigned int value);
extern unsigned int func_024AF8(int index, unsigned int bit);
extern void func_024AC8(int index, unsigned char set, unsigned char clear);
extern void func_024B18(int index, unsigned char value, unsigned char bit);
extern void func_0BC4D0(void);
extern char *func_10F9D0(int a);
extern unsigned int func_0C5A28(void);
extern void func_0C5F20(int mode, const char *text, const char *first, const char *second);
extern int func_0A7FD0(char *a, int b);
extern void func_0BCE30(void);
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

void func_0BB9A8(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001B1C84 == 0) {
        pressed = func_079AA0(0x6B10);
        held = func_0799F0(0x6B10);
        if (pressed & 8) {
            func_0A4928(0);
            func_018898(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0A4928(0);
            if (func_0AB880() == 0) {
                func_018898(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001B1CC8 += (0.10000001f * STEP);
            WrapRange(&D_001B1CC8, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001B1CC8 -= (0.10000001f * STEP);
            WrapRange(&D_001B1CC8, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0A8D30(D_0027A318);
            r = &D_001CA2D0[sel->idx];
            money = func_025BB8();
            if (func_024AF8(0x9A, r->fC) != 0) {
                func_024AC8(0x9B, r->fC, 0xFF);
                func_0BC4D0();
                func_0A4928(0xB);
            } else if (money < r->price) {
                func_0A4928(0xC);
            } else {
                D_001B1C84 = 1;
                func_0A8D30(D_0027A318);
            }
            sprintf(D_0027A3C0, func_10F9D0(0x1628), func_10F9D0(sel->text));
        } else {
            func_0A7FD0(D_0027A318, pressed);
        }
    } else if (D_001B1C84 == 1) {
        func_0C5F20(3, D_0027A3C0, func_10F9D0(0x173B), func_10F9D0(0x164A));
        answer = func_0C5A28();
        if (answer == 1) {
            bought = &D_001CA2D0[func_0A8D30(D_0027A318)->idx];
            func_025BB8();
            func_025BD8(bought->price);
            func_024B18(0x9A, 1, bought->fC);
            func_0BC4D0();
            func_0A4928(1);
            D_001B1C84 = 0;
        } else if (answer == 2) {
            func_0A4928(7);
            D_001B1C84 = 0;
        }
    }
    func_0BCE30();
}
