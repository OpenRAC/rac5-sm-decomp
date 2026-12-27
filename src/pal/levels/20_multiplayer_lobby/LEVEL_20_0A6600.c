/* RAC5 role
 * Symbol: func_0A6600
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
 * Evidence: func_022B30 is compared with the price field of the record in
 *   D_0012A150, func_022B50 receives that price after the first answer,
 *   func_021AC8 and func_021AE8 test and set a flag numbered by the same
 *   record, and D_00113228 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A72F0
 */

/* LEVEL_20.REL:0x0A72F0 */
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

extern int D_001131E4;
extern float D_00113228;
extern Rec D_0012A150[];
extern char D_0019D9D8[];
extern char D_0019DA80[];

extern unsigned int func_067228(int a);
extern int func_067178(int a);
extern int func_08F6B0(int a);
extern int func_0964D8(void);
extern void func_016950(int a, int b);
extern Sel *func_093988(char *p);
extern unsigned int func_022B30(void);
extern int func_022B50(unsigned int value);
extern unsigned int func_021AC8(int index, unsigned int bit);
extern void func_021A98(int index, unsigned char set, unsigned char clear);
extern void func_021AE8(int index, unsigned char value, unsigned char bit);
extern void func_0A7128(void);
extern char *func_0E2118(int a);
extern unsigned int func_0B0680(void);
extern void func_0B0B78(int mode, const char *text, const char *first, const char *second);
extern int func_092C28(char *a, int b);
extern void func_0A7A88(void);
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

void func_0A6600(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001131E4 == 0) {
        pressed = func_067228(0x6B10);
        held = func_067178(0x6B10);
        if (pressed & 8) {
            func_08F6B0(0);
            func_016950(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_08F6B0(0);
            if (func_0964D8() == 0) {
                func_016950(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_00113228 += (0.10000001f * STEP);
            WrapRange(&D_00113228, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_00113228 -= (0.10000001f * STEP);
            WrapRange(&D_00113228, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_093988(D_0019D9D8);
            r = &D_0012A150[sel->idx];
            money = func_022B30();
            if (func_021AC8(0x9A, r->fC) != 0) {
                func_021A98(0x9B, r->fC, 0xFF);
                func_0A7128();
                func_08F6B0(0xB);
            } else if (money < r->price) {
                func_08F6B0(0xC);
            } else {
                D_001131E4 = 1;
                func_093988(D_0019D9D8);
            }
            sprintf(D_0019DA80, func_0E2118(0x1628), func_0E2118(sel->text));
        } else {
            func_092C28(D_0019D9D8, pressed);
        }
    } else if (D_001131E4 == 1) {
        func_0B0B78(3, D_0019DA80, func_0E2118(0x173B), func_0E2118(0x164A));
        answer = func_0B0680();
        if (answer == 1) {
            bought = &D_0012A150[func_093988(D_0019D9D8)->idx];
            func_022B30();
            func_022B50(bought->price);
            func_021AE8(0x9A, 1, bought->fC);
            func_0A7128();
            func_08F6B0(1);
            D_001131E4 = 0;
        } else if (answer == 2) {
            func_08F6B0(7);
            D_001131E4 = 0;
        }
    }
    func_0A7A88();
}
