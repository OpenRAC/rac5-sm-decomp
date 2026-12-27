/* RAC5 role
 * Symbol: func_0C3808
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
 * Evidence: func_026220 is compared with the price field of the record in
 *   D_001E7390, func_026240 receives that price after the first answer,
 *   func_025208 and func_025228 test and set a flag numbered by the same
 *   record, and D_001D6098 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C4588
 */

/* LEVEL_23.REL:0x0C4588 */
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

extern int D_001D6054;
extern float D_001D6098;
extern Rec D_001E7390[];
extern char D_002FD558[];
extern char D_002FD600[];

extern unsigned int func_07DEE0(int a);
extern int func_07DE88(int a);
extern int func_0ACDE8(int a);
extern int func_0B38C0(void);
extern void func_019338(int a, int b);
extern Sel *func_0B11A0(char *p);
extern unsigned int func_026220(void);
extern int func_026240(unsigned int value);
extern unsigned int func_025208(int index, unsigned int bit);
extern void func_0251D8(int index, unsigned char set, unsigned char clear);
extern void func_025228(int index, unsigned char value, unsigned char bit);
extern void func_0C4330(void);
extern char *func_123C28(int a);
extern unsigned int func_0CD888(void);
extern void func_0CDD80(int mode, const char *text, const char *first, const char *second);
extern int func_0B0440(char *a, int b);
extern void func_0C4C90(void);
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

void func_0C3808(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001D6054 == 0) {
        pressed = func_07DEE0(0x6B10);
        held = func_07DE88(0x6B10);
        if (pressed & 8) {
            func_0ACDE8(0);
            func_019338(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0ACDE8(0);
            if (func_0B38C0() == 0) {
                func_019338(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001D6098 += (0.10000001f * STEP);
            WrapRange(&D_001D6098, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001D6098 -= (0.10000001f * STEP);
            WrapRange(&D_001D6098, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0B11A0(D_002FD558);
            r = &D_001E7390[sel->idx];
            money = func_026220();
            if (func_025208(0x9A, r->fC) != 0) {
                func_0251D8(0x9B, r->fC, 0xFF);
                func_0C4330();
                func_0ACDE8(0xB);
            } else if (money < r->price) {
                func_0ACDE8(0xC);
            } else {
                D_001D6054 = 1;
                func_0B11A0(D_002FD558);
            }
            sprintf(D_002FD600, func_123C28(0x1628), func_123C28(sel->text));
        } else {
            func_0B0440(D_002FD558, pressed);
        }
    } else if (D_001D6054 == 1) {
        func_0CDD80(3, D_002FD600, func_123C28(0x173B), func_123C28(0x164A));
        answer = func_0CD888();
        if (answer == 1) {
            bought = &D_001E7390[func_0B11A0(D_002FD558)->idx];
            func_026220();
            func_026240(bought->price);
            func_025228(0x9A, 1, bought->fC);
            func_0C4330();
            func_0ACDE8(1);
            D_001D6054 = 0;
        } else if (answer == 2) {
            func_0ACDE8(7);
            D_001D6054 = 0;
        }
    }
    func_0C4C90();
}
