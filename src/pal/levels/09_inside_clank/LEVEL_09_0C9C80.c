/* RAC5 role
 * Symbol: func_0C9C80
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
 * Evidence: func_0274F8 is compared with the price field of the record in
 *   D_001FDE10, func_027518 receives that price after the first answer,
 *   func_0264B8 and func_0264D8 test and set a flag numbered by the same
 *   record, and D_001ECA98 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0CAA70
 */

/* LEVEL_09.REL:0x0CAA70 */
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

extern int D_001ECA54;
extern float D_001ECA98;
extern Rec D_001FDE10[];
extern char D_00313898[];
extern char D_00313940[];

extern unsigned int func_0849D8(int a);
extern int func_084980(int a);
extern int func_0B32D0(int a);
extern int func_0B9DD0(void);
extern void func_019C18(int a, int b);
extern Sel *func_0B76B8(char *p);
extern unsigned int func_0274F8(void);
extern int func_027518(unsigned int value);
extern unsigned int func_0264B8(int index, unsigned int bit);
extern void func_026488(int index, unsigned char set, unsigned char clear);
extern void func_0264D8(int index, unsigned char value, unsigned char bit);
extern void func_0CA7A8(void);
extern char *func_12B448(int a);
extern unsigned int func_0D3D08(void);
extern void func_0D4200(int mode, const char *text, const char *first, const char *second);
extern int func_0B6958(char *a, int b);
extern void func_0CB108(void);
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

void func_0C9C80(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_001ECA54 == 0) {
        pressed = func_0849D8(0x6B10);
        held = func_084980(0x6B10);
        if (pressed & 8) {
            func_0B32D0(0);
            func_019C18(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B32D0(0);
            if (func_0B9DD0() == 0) {
                func_019C18(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_001ECA98 += (0.10000001f * STEP);
            WrapRange(&D_001ECA98, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_001ECA98 -= (0.10000001f * STEP);
            WrapRange(&D_001ECA98, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0B76B8(D_00313898);
            r = &D_001FDE10[sel->idx];
            money = func_0274F8();
            if (func_0264B8(0x9A, r->fC) != 0) {
                func_026488(0x9B, r->fC, 0xFF);
                func_0CA7A8();
                func_0B32D0(0xB);
            } else if (money < r->price) {
                func_0B32D0(0xC);
            } else {
                D_001ECA54 = 1;
                func_0B76B8(D_00313898);
            }
            sprintf(D_00313940, func_12B448(0x1628), func_12B448(sel->text));
        } else {
            func_0B6958(D_00313898, pressed);
        }
    } else if (D_001ECA54 == 1) {
        func_0D4200(3, D_00313940, func_12B448(0x173B), func_12B448(0x164A));
        answer = func_0D3D08();
        if (answer == 1) {
            bought = &D_001FDE10[func_0B76B8(D_00313898)->idx];
            func_0274F8();
            func_027518(bought->price);
            func_0264D8(0x9A, 1, bought->fC);
            func_0CA7A8();
            func_0B32D0(1);
            D_001ECA54 = 0;
        } else if (answer == 2) {
            func_0B32D0(7);
            D_001ECA54 = 0;
        }
    }
    func_0CB108();
}
