/* RAC5 role
 * Symbol: func_0CEA30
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
 * Evidence: func_028850 is compared with the price field of the record in
 *   D_00228F10, func_028870 receives that price after the first answer,
 *   func_027810 and func_027830 test and set a flag numbered by the same
 *   record, and D_00216F98 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CF820
 */

/* LEVEL_07.REL:0x0CF820 */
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

extern int D_00216F54;
extern float D_00216F98;
extern Rec D_00228F10[];
extern char D_00341A18[];
extern char D_00341AC0[];

extern unsigned int func_08A0F0(int a);
extern int func_08A098(int a);
extern int func_0B8080(int a);
extern int func_0BEB80(void);
extern void func_01AEE8(int a, int b);
extern Sel *func_0BC468(char *p);
extern unsigned int func_028850(void);
extern int func_028870(unsigned int value);
extern unsigned int func_027810(int index, unsigned int bit);
extern void func_0277E0(int index, unsigned char set, unsigned char clear);
extern void func_027830(int index, unsigned char value, unsigned char bit);
extern void func_0CF558(void);
extern char *func_1354B0(int a);
extern unsigned int func_0D8AB8(void);
extern void func_0D8FB0(int mode, const char *text, const char *first, const char *second);
extern int func_0BB708(char *a, int b);
extern void func_0CFEB8(void);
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

void func_0CEA30(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_00216F54 == 0) {
        pressed = func_08A0F0(0x6B10);
        held = func_08A098(0x6B10);
        if (pressed & 8) {
            func_0B8080(0);
            func_01AEE8(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B8080(0);
            if (func_0BEB80() == 0) {
                func_01AEE8(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_00216F98 += (0.10000001f * STEP);
            WrapRange(&D_00216F98, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_00216F98 -= (0.10000001f * STEP);
            WrapRange(&D_00216F98, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0BC468(D_00341A18);
            r = &D_00228F10[sel->idx];
            money = func_028850();
            if (func_027810(0x9A, r->fC) != 0) {
                func_0277E0(0x9B, r->fC, 0xFF);
                func_0CF558();
                func_0B8080(0xB);
            } else if (money < r->price) {
                func_0B8080(0xC);
            } else {
                D_00216F54 = 1;
                func_0BC468(D_00341A18);
            }
            sprintf(D_00341AC0, func_1354B0(0x1628), func_1354B0(sel->text));
        } else {
            func_0BB708(D_00341A18, pressed);
        }
    } else if (D_00216F54 == 1) {
        func_0D8FB0(3, D_00341AC0, func_1354B0(0x173B), func_1354B0(0x164A));
        answer = func_0D8AB8();
        if (answer == 1) {
            bought = &D_00228F10[func_0BC468(D_00341A18)->idx];
            func_028850();
            func_028870(bought->price);
            func_027830(0x9A, 1, bought->fC);
            func_0CF558();
            func_0B8080(1);
            D_00216F54 = 0;
        } else if (answer == 2) {
            func_0B8080(7);
            D_00216F54 = 0;
        }
    }
    func_0CFEB8();
}
