/* RAC5 role
 * Symbol: func_0CAF78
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
 * Evidence: func_027308 is compared with the price field of the record in
 *   D_00203110, func_027328 receives that price after the first answer,
 *   func_0261F0 and func_026210 test and set a flag numbered by the same
 *   record, and D_001F2018 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0CBD58
 */

/* LEVEL_05.REL:0x0CBD58 */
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

extern int D_001F1FD4;
extern float D_001F2018;
extern Rec D_00203110[];
extern char D_00317FD8[];
extern char D_00318080[];

extern unsigned int func_085978(int a);
extern int func_085920(int a);
extern int func_0B45C8(int a);
extern int func_0BB0C8(void);
extern void func_019DC0(int a, int b);
extern Sel *func_0B89B0(char *p);
extern unsigned int func_027308(void);
extern int func_027328(unsigned int value);
extern unsigned int func_0261F0(int index, unsigned int bit);
extern void func_0261C0(int index, unsigned char set, unsigned char clear);
extern void func_026210(int index, unsigned char value, unsigned char bit);
extern void func_0CBAA0(void);
extern char *func_12DE28(int a);
extern unsigned int func_0D5000(void);
extern void func_0D54F8(int mode, const char *text, const char *first, const char *second);
extern int func_0B7C50(char *a, int b);
extern void func_0CC400(void);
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

void func_0CAF78(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001F1FD4 == 0) {
        pressed = func_085978(0x6B10);
        held = func_085920(0x6B10);
        if (pressed & 8) {
            func_0B45C8(0);
            func_019DC0(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B45C8(0);
            if (func_0BB0C8() == 0) {
                func_019DC0(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001F2018 += (0.10000001f * STEP);
            WrapRange(&D_001F2018, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001F2018 -= (0.10000001f * STEP);
            WrapRange(&D_001F2018, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0B89B0(D_00317FD8);
            r = &D_00203110[sel->idx];
            money = func_027308();
            if (func_0261F0(0x9A, r->fC) != 0) {
                func_0261C0(0x9B, r->fC, 0xFF);
                func_0CBAA0();
                func_0B45C8(0xB);
            } else if (money < r->price) {
                func_0B45C8(0xC);
            } else {
                D_001F1FD4 = 1;
                func_0B89B0(D_00317FD8);
            }
            sprintf(D_00318080, func_12DE28(0x1628), func_12DE28(sel->text));
        } else {
            func_0B7C50(D_00317FD8, pressed);
        }
    } else if (D_001F1FD4 == 1) {
        func_0D54F8(3, D_00318080, func_12DE28(0x173B), func_12DE28(0x164A));
        answer = func_0D5000();
        if (answer == 1) {
            bought = &D_00203110[func_0B89B0(D_00317FD8)->idx];
            func_027308();
            func_027328(bought->price);
            func_026210(0x9A, 1, bought->fC);
            func_0CBAA0();
            func_0B45C8(1);
            D_001F1FD4 = 0;
        } else if (answer == 2) {
            func_0B45C8(7);
            D_001F1FD4 = 0;
        }
    }
    func_0CC400();
}
