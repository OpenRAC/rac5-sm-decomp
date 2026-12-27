/* RAC5 role
 * Symbol: func_0BB0A8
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
 * Evidence: func_0255C0 is compared with the price field of the record in
 *   D_001CA650, func_0255E0 receives that price after the first answer,
 *   func_024500 and func_024520 test and set a flag numbered by the same
 *   record, and D_001B1FC8 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0BBE08
 */

/* LEVEL_18.REL:0x0BBE08 */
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

extern int D_001B1F84;
extern float D_001B1FC8;
extern Rec D_001CA650[];
extern char D_0027A518[];
extern char D_0027A5C0[];

extern unsigned int func_078F38(int a);
extern int func_078E88(int a);
extern int func_0A40A8(int a);
extern int func_0AAF80(void);
extern void func_0181E0(int a, int b);
extern Sel *func_0A8430(char *p);
extern unsigned int func_0255C0(void);
extern int func_0255E0(unsigned int value);
extern unsigned int func_024500(int index, unsigned int bit);
extern void func_0244D0(int index, unsigned char set, unsigned char clear);
extern void func_024520(int index, unsigned char value, unsigned char bit);
extern void func_0BBBD0(void);
extern char *func_10DFE0(int a);
extern unsigned int func_0C5128(void);
extern void func_0C5620(int mode, const char *text, const char *first, const char *second);
extern int func_0A76D0(char *a, int b);
extern void func_0BC530(void);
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

void func_0BB0A8(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001B1F84 == 0) {
        pressed = func_078F38(0x6B10);
        held = func_078E88(0x6B10);
        if (pressed & 8) {
            func_0A40A8(0);
            func_0181E0(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0A40A8(0);
            if (func_0AAF80() == 0) {
                func_0181E0(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001B1FC8 += (0.10000001f * STEP);
            WrapRange(&D_001B1FC8, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001B1FC8 -= (0.10000001f * STEP);
            WrapRange(&D_001B1FC8, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0A8430(D_0027A518);
            r = &D_001CA650[sel->idx];
            money = func_0255C0();
            if (func_024500(0x9A, r->fC) != 0) {
                func_0244D0(0x9B, r->fC, 0xFF);
                func_0BBBD0();
                func_0A40A8(0xB);
            } else if (money < r->price) {
                func_0A40A8(0xC);
            } else {
                D_001B1F84 = 1;
                func_0A8430(D_0027A518);
            }
            sprintf(D_0027A5C0, func_10DFE0(0x1628), func_10DFE0(sel->text));
        } else {
            func_0A76D0(D_0027A518, pressed);
        }
    } else if (D_001B1F84 == 1) {
        func_0C5620(3, D_0027A5C0, func_10DFE0(0x173B), func_10DFE0(0x164A));
        answer = func_0C5128();
        if (answer == 1) {
            bought = &D_001CA650[func_0A8430(D_0027A518)->idx];
            func_0255C0();
            func_0255E0(bought->price);
            func_024520(0x9A, 1, bought->fC);
            func_0BBBD0();
            func_0A40A8(1);
            D_001B1F84 = 0;
        } else if (answer == 2) {
            func_0A40A8(7);
            D_001B1F84 = 0;
        }
    }
    func_0BC530();
}
