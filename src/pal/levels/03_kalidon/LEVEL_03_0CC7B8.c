/* RAC5 role
 * Symbol: func_0CC7B8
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
 * Evidence: func_0283D0 is compared with the price field of the record in
 *   D_0022D110, func_0283F0 receives that price after the first answer,
 *   func_027390 and func_0273B0 test and set a flag numbered by the same
 *   record, and D_0021B318 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0CD5A8
 */

/* LEVEL_03.REL:0x0CD5A8 */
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

extern int D_0021B2D4;
extern float D_0021B318;
extern Rec D_0022D110[];
extern char D_00346F98[];
extern char D_00347040[];

extern unsigned int func_087E78(int a);
extern int func_087E20(int a);
extern int func_0B5E08(int a);
extern int func_0BC908(void);
extern void func_01A590(int a, int b);
extern Sel *func_0BA1F0(char *p);
extern unsigned int func_0283D0(void);
extern int func_0283F0(unsigned int value);
extern unsigned int func_027390(int index, unsigned int bit);
extern void func_027360(int index, unsigned char set, unsigned char clear);
extern void func_0273B0(int index, unsigned char value, unsigned char bit);
extern void func_0CD2E0(void);
extern char *func_130878(int a);
extern unsigned int func_0D6840(void);
extern void func_0D6D38(int mode, const char *text, const char *first, const char *second);
extern int func_0B9490(char *a, int b);
extern void func_0CDC40(void);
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

void func_0CC7B8(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_0021B2D4 == 0) {
        pressed = func_087E78(0x6B10);
        held = func_087E20(0x6B10);
        if (pressed & 8) {
            func_0B5E08(0);
            func_01A590(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B5E08(0);
            if (func_0BC908() == 0) {
                func_01A590(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_0021B318 += (0.10000001f * STEP);
            WrapRange(&D_0021B318, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_0021B318 -= (0.10000001f * STEP);
            WrapRange(&D_0021B318, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0BA1F0(D_00346F98);
            r = &D_0022D110[sel->idx];
            money = func_0283D0();
            if (func_027390(0x9A, r->fC) != 0) {
                func_027360(0x9B, r->fC, 0xFF);
                func_0CD2E0();
                func_0B5E08(0xB);
            } else if (money < r->price) {
                func_0B5E08(0xC);
            } else {
                D_0021B2D4 = 1;
                func_0BA1F0(D_00346F98);
            }
            sprintf(D_00347040, func_130878(0x1628), func_130878(sel->text));
        } else {
            func_0B9490(D_00346F98, pressed);
        }
    } else if (D_0021B2D4 == 1) {
        func_0D6D38(3, D_00347040, func_130878(0x173B), func_130878(0x164A));
        answer = func_0D6840();
        if (answer == 1) {
            bought = &D_0022D110[func_0BA1F0(D_00346F98)->idx];
            func_0283D0();
            func_0283F0(bought->price);
            func_0273B0(0x9A, 1, bought->fC);
            func_0CD2E0();
            func_0B5E08(1);
            D_0021B2D4 = 0;
        } else if (answer == 2) {
            func_0B5E08(7);
            D_0021B2D4 = 0;
        }
    }
    func_0CDC40();
}
