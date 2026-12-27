/* RAC5 role
 * Symbol: func_0BC0D0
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
 * Evidence: func_026010 is compared with the price field of the record in
 *   D_001C90D0, func_026030 receives that price after the first answer,
 *   func_024F50 and func_024F70 test and set a flag numbered by the same
 *   record, and D_001B0B48 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0BCE30
 */

/* LEVEL_16.REL:0x0BCE30 */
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

extern int D_001B0B04;
extern float D_001B0B48;
extern Rec D_001C90D0[];
extern char D_0027A198[];
extern char D_0027A240[];

extern unsigned int func_0795B8(int a);
extern int func_079508(int a);
extern int func_0A50B0(int a);
extern int func_0ABFA8(void);
extern void func_018B98(int a, int b);
extern Sel *func_0A9458(char *p);
extern unsigned int func_026010(void);
extern int func_026030(unsigned int value);
extern unsigned int func_024F50(int index, unsigned int bit);
extern void func_024F20(int index, unsigned char set, unsigned char clear);
extern void func_024F70(int index, unsigned char value, unsigned char bit);
extern void func_0BCBF8(void);
extern char *func_10F330(int a);
extern unsigned int func_0C6150(void);
extern void func_0C6648(int mode, const char *text, const char *first, const char *second);
extern int func_0A86F8(char *a, int b);
extern void func_0BD558(void);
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

void func_0BC0D0(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001B0B04 == 0) {
        pressed = func_0795B8(0x6B10);
        held = func_079508(0x6B10);
        if (pressed & 8) {
            func_0A50B0(0);
            func_018B98(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0A50B0(0);
            if (func_0ABFA8() == 0) {
                func_018B98(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001B0B48 += (0.10000001f * STEP);
            WrapRange(&D_001B0B48, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001B0B48 -= (0.10000001f * STEP);
            WrapRange(&D_001B0B48, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0A9458(D_0027A198);
            r = &D_001C90D0[sel->idx];
            money = func_026010();
            if (func_024F50(0x9A, r->fC) != 0) {
                func_024F20(0x9B, r->fC, 0xFF);
                func_0BCBF8();
                func_0A50B0(0xB);
            } else if (money < r->price) {
                func_0A50B0(0xC);
            } else {
                D_001B0B04 = 1;
                func_0A9458(D_0027A198);
            }
            sprintf(D_0027A240, func_10F330(0x1628), func_10F330(sel->text));
        } else {
            func_0A86F8(D_0027A198, pressed);
        }
    } else if (D_001B0B04 == 1) {
        func_0C6648(3, D_0027A240, func_10F330(0x173B), func_10F330(0x164A));
        answer = func_0C6150();
        if (answer == 1) {
            bought = &D_001C90D0[func_0A9458(D_0027A198)->idx];
            func_026010();
            func_026030(bought->price);
            func_024F70(0x9A, 1, bought->fC);
            func_0BCBF8();
            func_0A50B0(1);
            D_001B0B04 = 0;
        } else if (answer == 2) {
            func_0A50B0(7);
            D_001B0B04 = 0;
        }
    }
    func_0BD558();
}
