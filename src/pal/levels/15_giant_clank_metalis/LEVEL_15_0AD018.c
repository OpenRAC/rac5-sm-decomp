/* RAC5 role
 * Symbol: func_0AD018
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
 * Evidence: func_0222F8 is compared with the price field of the record in
 *   D_00168990, func_022318 receives that price after the first answer,
 *   func_0214A0 and func_0214C0 test and set a flag numbered by the same
 *   record, and D_00157918 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0ADD58
 */

/* LEVEL_15.REL:0x0ADD58 */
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

extern int D_001578D4;
extern float D_00157918;
extern Rec D_00168990[];
extern char D_00243958[];
extern char D_00243A00[];

extern unsigned int func_06C700(int a);
extern int func_06C6A8(int a);
extern int func_096530(int a);
extern int func_09D168(void);
extern void func_016A10(int a, int b);
extern Sel *func_09AA50(char *p);
extern unsigned int func_0222F8(void);
extern int func_022318(unsigned int value);
extern unsigned int func_0214A0(int index, unsigned int bit);
extern void func_021470(int index, unsigned char set, unsigned char clear);
extern void func_0214C0(int index, unsigned char value, unsigned char bit);
extern void func_0ADB40(void);
extern char *func_0F1378(int a);
extern unsigned int func_0B7098(void);
extern void func_0B7590(int mode, const char *text, const char *first, const char *second);
extern int func_099CF0(char *a, int b);
extern void func_0AE4A0(void);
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

void func_0AD018(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001578D4 == 0) {
        pressed = func_06C700(0x6B10);
        held = func_06C6A8(0x6B10);
        if (pressed & 8) {
            func_096530(0);
            func_016A10(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_096530(0);
            if (func_09D168() == 0) {
                func_016A10(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_00157918 += (0.10000001f * STEP);
            WrapRange(&D_00157918, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_00157918 -= (0.10000001f * STEP);
            WrapRange(&D_00157918, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_09AA50(D_00243958);
            r = &D_00168990[sel->idx];
            money = func_0222F8();
            if (func_0214A0(0x9A, r->fC) != 0) {
                func_021470(0x9B, r->fC, 0xFF);
                func_0ADB40();
                func_096530(0xB);
            } else if (money < r->price) {
                func_096530(0xC);
            } else {
                D_001578D4 = 1;
                func_09AA50(D_00243958);
            }
            sprintf(D_00243A00, func_0F1378(0x1628), func_0F1378(sel->text));
        } else {
            func_099CF0(D_00243958, pressed);
        }
    } else if (D_001578D4 == 1) {
        func_0B7590(3, D_00243A00, func_0F1378(0x173B), func_0F1378(0x164A));
        answer = func_0B7098();
        if (answer == 1) {
            bought = &D_00168990[func_09AA50(D_00243958)->idx];
            func_0222F8();
            func_022318(bought->price);
            func_0214C0(0x9A, 1, bought->fC);
            func_0ADB40();
            func_096530(1);
            D_001578D4 = 0;
        } else if (answer == 2) {
            func_096530(7);
            D_001578D4 = 0;
        }
    }
    func_0AE4A0();
}
