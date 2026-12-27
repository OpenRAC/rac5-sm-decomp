/* RAC5 role
 * Symbol: func_0BB610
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
 * Evidence: func_025990 is compared with the price field of the record in
 *   D_001BC550, func_0259B0 receives that price after the first answer,
 *   func_0248D0 and func_0248F0 test and set a flag numbered by the same
 *   record, and D_001A4148 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0BC370
 */

/* LEVEL_17.REL:0x0BC370 */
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

extern int D_001A4104;
extern float D_001A4148;
extern Rec D_001BC550[];
extern char D_0026B498[];
extern char D_0026B540[];

extern unsigned int func_07A030(int a);
extern int func_079F80(int a);
extern int func_0A4590(int a);
extern int func_0AB4E8(void);
extern void func_018518(int a, int b);
extern Sel *func_0A8998(char *p);
extern unsigned int func_025990(void);
extern int func_0259B0(unsigned int value);
extern unsigned int func_0248D0(int index, unsigned int bit);
extern void func_0248A0(int index, unsigned char set, unsigned char clear);
extern void func_0248F0(int index, unsigned char value, unsigned char bit);
extern void func_0BC138(void);
extern char *func_10E8A8(int a);
extern unsigned int func_0C5690(void);
extern void func_0C5B88(int mode, const char *text, const char *first, const char *second);
extern int func_0A7C38(char *a, int b);
extern void func_0BCA98(void);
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

void func_0BB610(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001A4104 == 0) {
        pressed = func_07A030(0x6B10);
        held = func_079F80(0x6B10);
        if (pressed & 8) {
            func_0A4590(0);
            func_018518(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0A4590(0);
            if (func_0AB4E8() == 0) {
                func_018518(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001A4148 += (0.10000001f * STEP);
            WrapRange(&D_001A4148, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001A4148 -= (0.10000001f * STEP);
            WrapRange(&D_001A4148, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0A8998(D_0026B498);
            r = &D_001BC550[sel->idx];
            money = func_025990();
            if (func_0248D0(0x9A, r->fC) != 0) {
                func_0248A0(0x9B, r->fC, 0xFF);
                func_0BC138();
                func_0A4590(0xB);
            } else if (money < r->price) {
                func_0A4590(0xC);
            } else {
                D_001A4104 = 1;
                func_0A8998(D_0026B498);
            }
            sprintf(D_0026B540, func_10E8A8(0x1628), func_10E8A8(sel->text));
        } else {
            func_0A7C38(D_0026B498, pressed);
        }
    } else if (D_001A4104 == 1) {
        func_0C5B88(3, D_0026B540, func_10E8A8(0x173B), func_10E8A8(0x164A));
        answer = func_0C5690();
        if (answer == 1) {
            bought = &D_001BC550[func_0A8998(D_0026B498)->idx];
            func_025990();
            func_0259B0(bought->price);
            func_0248F0(0x9A, 1, bought->fC);
            func_0BC138();
            func_0A4590(1);
            D_001A4104 = 0;
        } else if (answer == 2) {
            func_0A4590(7);
            D_001A4104 = 0;
        }
    }
    func_0BCA98();
}
