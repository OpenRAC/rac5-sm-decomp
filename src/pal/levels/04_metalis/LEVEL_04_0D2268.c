/* RAC5 role
 * Symbol: func_0D2268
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
 * Evidence: func_028158 is compared with the price field of the record in
 *   D_0022DB90, func_028178 receives that price after the first answer,
 *   func_027140 and func_027160 test and set a flag numbered by the same
 *   record, and D_0021C158 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D3058
 */

/* LEVEL_04.REL:0x0D3058 */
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

extern int D_0021C114;
extern float D_0021C158;
extern Rec D_0022DB90[];
extern char D_00346918[];
extern char D_003469C0[];

extern unsigned int func_08B2B8(int a);
extern int func_08B260(int a);
extern int func_0BB828(int a);
extern int func_0C2338(void);
extern void func_01A4A8(int a, int b);
extern Sel *func_0BFBE8(char *p);
extern unsigned int func_028158(void);
extern int func_028178(unsigned int value);
extern unsigned int func_027140(int index, unsigned int bit);
extern void func_027110(int index, unsigned char set, unsigned char clear);
extern void func_027160(int index, unsigned char value, unsigned char bit);
extern void func_0D2D90(void);
extern char *func_13E930(int a);
extern unsigned int func_0DC308(void);
extern void func_0DC800(int mode, const char *text, const char *first, const char *second);
extern int func_0BEE88(char *a, int b);
extern void func_0D36F0(void);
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

void func_0D2268(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_0021C114 == 0) {
        pressed = func_08B2B8(0x6B10);
        held = func_08B260(0x6B10);
        if (pressed & 8) {
            func_0BB828(0);
            func_01A4A8(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0BB828(0);
            if (func_0C2338() == 0) {
                func_01A4A8(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_0021C158 += (0.10000001f * STEP);
            WrapRange(&D_0021C158, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_0021C158 -= (0.10000001f * STEP);
            WrapRange(&D_0021C158, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0BFBE8(D_00346918);
            r = &D_0022DB90[sel->idx];
            money = func_028158();
            if (func_027140(0x9A, r->fC) != 0) {
                func_027110(0x9B, r->fC, 0xFF);
                func_0D2D90();
                func_0BB828(0xB);
            } else if (money < r->price) {
                func_0BB828(0xC);
            } else {
                D_0021C114 = 1;
                func_0BFBE8(D_00346918);
            }
            sprintf(D_003469C0, func_13E930(0x1628), func_13E930(sel->text));
        } else {
            func_0BEE88(D_00346918, pressed);
        }
    } else if (D_0021C114 == 1) {
        func_0DC800(3, D_003469C0, func_13E930(0x173B), func_13E930(0x164A));
        answer = func_0DC308();
        if (answer == 1) {
            bought = &D_0022DB90[func_0BFBE8(D_00346918)->idx];
            func_028158();
            func_028178(bought->price);
            func_027160(0x9A, 1, bought->fC);
            func_0D2D90();
            func_0BB828(1);
            D_0021C114 = 0;
        } else if (answer == 2) {
            func_0BB828(7);
            D_0021C114 = 0;
        }
    }
    func_0D36F0();
}
