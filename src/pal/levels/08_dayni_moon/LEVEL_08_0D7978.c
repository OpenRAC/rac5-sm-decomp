/* RAC5 role
 * Symbol: func_0D7978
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
 * Evidence: func_028B18 is compared with the price field of the record in
 *   D_0025DE90, func_028B38 receives that price after the first answer,
 *   func_027AD8 and func_027AF8 test and set a flag numbered by the same
 *   record, and D_0024BB58 is wrapped between minus and plus pi. That the
 *   money is bolts and that the page is a shop is inferred from this.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D8768
 */

/* LEVEL_08.REL:0x0D8768 */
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

extern int D_0024BB14;
extern float D_0024BB58;
extern Rec D_0025DE90[];
extern char D_0037B398[];
extern char D_0037B440[];

extern unsigned int func_090070(int a);
extern int func_090018(int a);
extern int func_0C0F10(int a);
extern int func_0C7A48(void);
extern void func_01B1A0(int a, int b);
extern Sel *func_0C52F8(char *p);
extern unsigned int func_028B18(void);
extern int func_028B38(unsigned int value);
extern unsigned int func_027AD8(int index, unsigned int bit);
extern void func_027AA8(int index, unsigned char set, unsigned char clear);
extern void func_027AF8(int index, unsigned char value, unsigned char bit);
extern void func_0D84A0(void);
extern char *func_1439E8(int a);
extern unsigned int func_0E1A18(void);
extern void func_0E1F10(int mode, const char *text, const char *first, const char *second);
extern int func_0C4598(char *a, int b);
extern void func_0D8E00(void);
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

void func_0D7978(void)
{
    unsigned int pressed;
    unsigned int held;
    unsigned int money;
    Sel *sel;
    Rec *r;
    Rec *bought;
    int answer;

    if (D_0024BB14 == 0) {
        pressed = func_090070(0x6B10);
        held = func_090018(0x6B10);
        if (pressed & 8) {
            func_0C0F10(0);
            func_01B1A0(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0C0F10(0);
            if (func_0C7A48() == 0) {
                func_01B1A0(4, 0);
                return;
            }
        } else if (held & 0x200) {
            D_0024BB58 += (0.10000001f * STEP);
            WrapRange(&D_0024BB58, -3.1415927f, 3.1415927f);
        } else if (held & 0x100) {
            D_0024BB58 -= (0.10000001f * STEP);
            WrapRange(&D_0024BB58, -3.1415927f, 3.1415927f);
        } else if (pressed & 0x4000) {
            sel = func_0C52F8(D_0037B398);
            r = &D_0025DE90[sel->idx];
            money = func_028B18();
            if (func_027AD8(0x9A, r->fC) != 0) {
                func_027AA8(0x9B, r->fC, 0xFF);
                func_0D84A0();
                func_0C0F10(0xB);
            } else if (money < r->price) {
                func_0C0F10(0xC);
            } else {
                D_0024BB14 = 1;
                func_0C52F8(D_0037B398);
            }
            sprintf(D_0037B440, func_1439E8(0x1628), func_1439E8(sel->text));
        } else {
            func_0C4598(D_0037B398, pressed);
        }
    } else if (D_0024BB14 == 1) {
        func_0E1F10(3, D_0037B440, func_1439E8(0x173B), func_1439E8(0x164A));
        answer = func_0E1A18();
        if (answer == 1) {
            bought = &D_0025DE90[func_0C52F8(D_0037B398)->idx];
            func_028B18();
            func_028B38(bought->price);
            func_027AF8(0x9A, 1, bought->fC);
            func_0D84A0();
            func_0C0F10(1);
            D_0024BB14 = 0;
        } else if (answer == 2) {
            func_0C0F10(7);
            D_0024BB14 = 0;
        }
    }
    func_0D8E00();
}
