/* RAC5 role
 * Symbol: func_0C6318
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
 * Evidence: func_025C78 is compared with the price field of the record in
 *   D_001E4F90, func_025C98 receives that price after the first answer,
 *   func_024DE0 and func_024E00 test and set a flag numbered by the same
 *   record, and D_001D3918 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C70A8
 */

/* LEVEL_24.REL:0x0C70A8 */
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

extern int D_001D38D4;
extern float D_001D3918;
extern Rec D_001E4F90[];
extern char D_002F7FD8[];
extern char D_002F8080[];

extern unsigned int func_0812C0(int a);
extern int func_081268(int a);
extern int func_0AF8B0(int a);
extern int func_0B63E8(void);
extern void func_018E18(int a, int b);
extern Sel *func_0B3C98(char *p);
extern unsigned int func_025C78(void);
extern int func_025C98(unsigned int value);
extern unsigned int func_024DE0(int index, unsigned int bit);
extern void func_024DB0(int index, unsigned char set, unsigned char clear);
extern void func_024E00(int index, unsigned char value, unsigned char bit);
extern void func_0C6E40(void);
extern char *func_127FB0(int a);
extern unsigned int func_0D03B0(void);
extern void func_0D08A8(int mode, const char *text, const char *first, const char *second);
extern int func_0B2F38(char *a, int b);
extern void func_0C77A0(void);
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

void func_0C6318(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001D38D4 == 0) {
        pressed = func_0812C0(0x6B10);
        held = func_081268(0x6B10);
        if (pressed & 8) {
            func_0AF8B0(0);
            func_018E18(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0AF8B0(0);
            if (func_0B63E8() == 0) {
                func_018E18(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001D3918 += (0.10000001f * STEP);
            WrapRange(&D_001D3918, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001D3918 -= (0.10000001f * STEP);
            WrapRange(&D_001D3918, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0B3C98(D_002F7FD8);
            r = &D_001E4F90[sel->idx];
            money = func_025C78();
            if (func_024DE0(0x9A, r->fC) != 0) {
                func_024DB0(0x9B, r->fC, 0xFF);
                func_0C6E40();
                func_0AF8B0(0xB);
            } else if (money < r->price) {
                func_0AF8B0(0xC);
            } else {
                D_001D38D4 = 1;
                func_0B3C98(D_002F7FD8);
            }
            sprintf(D_002F8080, func_127FB0(0x1628), func_127FB0(sel->text));
        } else {
            func_0B2F38(D_002F7FD8, pressed);
        }
    } else if (D_001D38D4 == 1) {
        func_0D08A8(3, D_002F8080, func_127FB0(0x173B), func_127FB0(0x164A));
        answer = func_0D03B0();
        if (answer == 1) {
            bought = &D_001E4F90[func_0B3C98(D_002F7FD8)->idx];
            func_025C78();
            func_025C98(bought->price);
            func_024E00(0x9A, 1, bought->fC);
            func_0C6E40();
            func_0AF8B0(1);
            D_001D38D4 = 0;
        } else if (answer == 2) {
            func_0AF8B0(7);
            D_001D38D4 = 0;
        }
    }
    func_0C77A0();
}
