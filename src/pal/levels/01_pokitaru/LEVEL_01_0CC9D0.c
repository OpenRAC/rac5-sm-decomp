/* RAC5 role
 * Symbol: func_0CC9D0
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
 * Evidence: func_0284F0 is compared with the price field of the record in
 *   D_00214210, func_028510 receives that price after the first answer,
 *   func_0274B0 and func_0274D0 test and set a flag numbered by the same
 *   record, and D_00202C98 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0CD7C0
 */

/* LEVEL_01.REL:0x0CD7C0 */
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

extern int D_00202C54;
extern float D_00202C98;
extern Rec D_00214210[];
extern char D_0032C118[];
extern char D_0032C1C0[];

extern unsigned int func_088020(int a);
extern int func_087FC8(int a);
extern int func_0B6020(int a);
extern int func_0BCB20(void);
extern void func_01A828(int a, int b);
extern Sel *func_0BA408(char *p);
extern unsigned int func_0284F0(void);
extern int func_028510(unsigned int value);
extern unsigned int func_0274B0(int index, unsigned int bit);
extern void func_027480(int index, unsigned char set, unsigned char clear);
extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern void func_0CD4F8(void);
extern char *func_1324B0(int a);
extern unsigned int func_0D6A58(void);
extern void func_0D6F50(int mode, const char *text, const char *first, const char *second);
extern int func_0B96A8(char *a, int b);
extern void func_0CDE58(void);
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

void func_0CC9D0(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_00202C54 == 0) {
        pressed = func_088020(0x6B10);
        held = func_087FC8(0x6B10);
        if (pressed & 8) {
            func_0B6020(0);
            func_01A828(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B6020(0);
            if (func_0BCB20() == 0) {
                func_01A828(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_00202C98 += (0.10000001f * STEP);
            WrapRange(&D_00202C98, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_00202C98 -= (0.10000001f * STEP);
            WrapRange(&D_00202C98, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0BA408(D_0032C118);
            r = &D_00214210[sel->idx];
            money = func_0284F0();
            if (func_0274B0(0x9A, r->fC) != 0) {
                func_027480(0x9B, r->fC, 0xFF);
                func_0CD4F8();
                func_0B6020(0xB);
            } else if (money < r->price) {
                func_0B6020(0xC);
            } else {
                D_00202C54 = 1;
                func_0BA408(D_0032C118);
            }
            sprintf(D_0032C1C0, func_1324B0(0x1628), func_1324B0(sel->text));
        } else {
            func_0B96A8(D_0032C118, pressed);
        }
    } else if (D_00202C54 == 1) {
        func_0D6F50(3, D_0032C1C0, func_1324B0(0x173B), func_1324B0(0x164A));
        answer = func_0D6A58();
        if (answer == 1) {
            bought = &D_00214210[func_0BA408(D_0032C118)->idx];
            func_0284F0();
            func_028510(bought->price);
            func_0274D0(0x9A, 1, bought->fC);
            func_0CD4F8();
            func_0B6020(1);
            D_00202C54 = 0;
        } else if (answer == 2) {
            func_0B6020(7);
            D_00202C54 = 0;
        }
    }
    func_0CDE58();
}
