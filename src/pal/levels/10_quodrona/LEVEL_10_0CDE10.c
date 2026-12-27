/* RAC5 role
 * Symbol: func_0CDE10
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
 * Evidence: func_027DF8 is compared with the price field of the record in
 *   D_0021D190, func_027E18 receives that price after the first answer,
 *   func_026D90 and func_026DB0 test and set a flag numbered by the same
 *   record, and D_0020BC98 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CEC00
 */

/* LEVEL_10.REL:0x0CEC00 */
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

extern int D_0020BC54;
extern float D_0020BC98;
extern Rec D_0021D190[];
extern char D_00335518[];
extern char D_003355C0[];

extern unsigned int func_088388(int a);
extern int func_088330(int a);
extern int func_0B71F8(int a);
extern int func_0BDE70(void);
extern void func_019EA8(int a, int b);
extern Sel *func_0BB750(char *p);
extern unsigned int func_027DF8(void);
extern int func_027E18(unsigned int value);
extern unsigned int func_026D90(int index, unsigned int bit);
extern void func_026D60(int index, unsigned char set, unsigned char clear);
extern void func_026DB0(int index, unsigned char value, unsigned char bit);
extern void func_0CE938(void);
extern char *func_130310(int a);
extern unsigned int func_0D7E98(void);
extern void func_0D8390(int mode, const char *text, const char *first, const char *second);
extern int func_0BA9F0(char *a, int b);
extern void func_0CF298(void);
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

void func_0CDE10(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_0020BC54 == 0) {
        pressed = func_088388(0x6B10);
        held = func_088330(0x6B10);
        if (pressed & 8) {
            func_0B71F8(0);
            func_019EA8(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B71F8(0);
            if (func_0BDE70() == 0) {
                func_019EA8(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_0020BC98 += (0.10000001f * STEP);
            WrapRange(&D_0020BC98, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_0020BC98 -= (0.10000001f * STEP);
            WrapRange(&D_0020BC98, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0BB750(D_00335518);
            r = &D_0021D190[sel->idx];
            money = func_027DF8();
            if (func_026D90(0x9A, r->fC) != 0) {
                func_026D60(0x9B, r->fC, 0xFF);
                func_0CE938();
                func_0B71F8(0xB);
            } else if (money < r->price) {
                func_0B71F8(0xC);
            } else {
                D_0020BC54 = 1;
                func_0BB750(D_00335518);
            }
            sprintf(D_003355C0, func_130310(0x1628), func_130310(sel->text));
        } else {
            func_0BA9F0(D_00335518, pressed);
        }
    } else if (D_0020BC54 == 1) {
        func_0D8390(3, D_003355C0, func_130310(0x173B), func_130310(0x164A));
        answer = func_0D7E98();
        if (answer == 1) {
            bought = &D_0021D190[func_0BB750(D_00335518)->idx];
            func_027DF8();
            func_027E18(bought->price);
            func_026DB0(0x9A, 1, bought->fC);
            func_0CE938();
            func_0B71F8(1);
            D_0020BC54 = 0;
        } else if (answer == 2) {
            func_0B71F8(7);
            D_0020BC54 = 0;
        }
    }
    func_0CF298();
}
