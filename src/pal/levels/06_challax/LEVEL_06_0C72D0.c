/* RAC5 role
 * Symbol: func_0C72D0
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
 * Evidence: func_026AA0 is compared with the price field of the record in
 *   D_00203090, func_026AC0 receives that price after the first answer,
 *   func_025960 and func_025980 test and set a flag numbered by the same
 *   record, and D_001F1B98 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C80B0
 */

/* LEVEL_06.REL:0x0C80B0 */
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

extern int D_001F1B54;
extern float D_001F1B98;
extern Rec D_00203090[];
extern char D_00318E98[];
extern char D_00318F40[];

extern unsigned int func_080E98(int a);
extern int func_080E40(int a);
extern int func_0B0848(int a);
extern int func_0B7420(void);
extern void func_019028(int a, int b);
extern Sel *func_0B4D08(char *p);
extern unsigned int func_026AA0(void);
extern int func_026AC0(unsigned int value);
extern unsigned int func_025960(int index, unsigned int bit);
extern void func_025930(int index, unsigned char set, unsigned char clear);
extern void func_025980(int index, unsigned char value, unsigned char bit);
extern void func_0C7DF8(void);
extern char *func_128B80(int a);
extern unsigned int func_0D1358(void);
extern void func_0D1850(int mode, const char *text, const char *first, const char *second);
extern int func_0B3FA8(char *a, int b);
extern void func_0C8758(void);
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

void func_0C72D0(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001F1B54 == 0) {
        pressed = func_080E98(0x6B10);
        held = func_080E40(0x6B10);
        if (pressed & 8) {
            func_0B0848(0);
            func_019028(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B0848(0);
            if (func_0B7420() == 0) {
                func_019028(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001F1B98 += (0.10000001f * STEP);
            WrapRange(&D_001F1B98, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001F1B98 -= (0.10000001f * STEP);
            WrapRange(&D_001F1B98, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0B4D08(D_00318E98);
            r = &D_00203090[sel->idx];
            money = func_026AA0();
            if (func_025960(0x9A, r->fC) != 0) {
                func_025930(0x9B, r->fC, 0xFF);
                func_0C7DF8();
                func_0B0848(0xB);
            } else if (money < r->price) {
                func_0B0848(0xC);
            } else {
                D_001F1B54 = 1;
                func_0B4D08(D_00318E98);
            }
            sprintf(D_00318F40, func_128B80(0x1628), func_128B80(sel->text));
        } else {
            func_0B3FA8(D_00318E98, pressed);
        }
    } else if (D_001F1B54 == 1) {
        func_0D1850(3, D_00318F40, func_128B80(0x173B), func_128B80(0x164A));
        answer = func_0D1358();
        if (answer == 1) {
            bought = &D_00203090[func_0B4D08(D_00318E98)->idx];
            func_026AA0();
            func_026AC0(bought->price);
            func_025980(0x9A, 1, bought->fC);
            func_0C7DF8();
            func_0B0848(1);
            D_001F1B54 = 0;
        } else if (answer == 2) {
            func_0B0848(7);
            D_001F1B54 = 0;
        }
    }
    func_0C8758();
}
