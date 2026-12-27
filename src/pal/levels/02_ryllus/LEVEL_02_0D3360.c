/* RAC5 role
 * Symbol: func_0D3360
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
 * Evidence: func_028CD8 is compared with the price field of the record in
 *   D_00229190, func_028CF8 receives that price after the first answer,
 *   func_027C98 and func_027CB8 test and set a flag numbered by the same
 *   record, and D_00217C58 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D4150
 */

/* LEVEL_02.REL:0x0D4150 */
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

extern int D_00217C14;
extern float D_00217C58;
extern Rec D_00229190[];
extern char D_00343618[];
extern char D_003436C0[];

extern unsigned int func_08E950(int a);
extern int func_08E8F8(int a);
extern int func_0BC930(int a);
extern int func_0C3430(void);
extern void func_01B188(int a, int b);
extern Sel *func_0C0D18(char *p);
extern unsigned int func_028CD8(void);
extern int func_028CF8(unsigned int value);
extern unsigned int func_027C98(int index, unsigned int bit);
extern void func_027C68(int index, unsigned char set, unsigned char clear);
extern void func_027CB8(int index, unsigned char value, unsigned char bit);
extern void func_0D3E88(void);
extern char *func_138860(int a);
extern unsigned int func_0DD3E8(void);
extern void func_0DD8E0(int mode, const char *text, const char *first, const char *second);
extern int func_0BFFB8(char *a, int b);
extern void func_0D47E8(void);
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

void func_0D3360(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_00217C14 == 0) {
        pressed = func_08E950(0x6B10);
        held = func_08E8F8(0x6B10);
        if (pressed & 8) {
            func_0BC930(0);
            func_01B188(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0BC930(0);
            if (func_0C3430() == 0) {
                func_01B188(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_00217C58 += (0.10000001f * STEP);
            WrapRange(&D_00217C58, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_00217C58 -= (0.10000001f * STEP);
            WrapRange(&D_00217C58, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0C0D18(D_00343618);
            r = &D_00229190[sel->idx];
            money = func_028CD8();
            if (func_027C98(0x9A, r->fC) != 0) {
                func_027C68(0x9B, r->fC, 0xFF);
                func_0D3E88();
                func_0BC930(0xB);
            } else if (money < r->price) {
                func_0BC930(0xC);
            } else {
                D_00217C14 = 1;
                func_0C0D18(D_00343618);
            }
            sprintf(D_003436C0, func_138860(0x1628), func_138860(sel->text));
        } else {
            func_0BFFB8(D_00343618, pressed);
        }
    } else if (D_00217C14 == 1) {
        func_0DD8E0(3, D_003436C0, func_138860(0x173B), func_138860(0x164A));
        answer = func_0DD3E8();
        if (answer == 1) {
            bought = &D_00229190[func_0C0D18(D_00343618)->idx];
            func_028CD8();
            func_028CF8(bought->price);
            func_027CB8(0x9A, 1, bought->fC);
            func_0D3E88();
            func_0BC930(1);
            D_00217C14 = 0;
        } else if (answer == 2) {
            func_0BC930(7);
            D_00217C14 = 0;
        }
    }
    func_0D47E8();
}
