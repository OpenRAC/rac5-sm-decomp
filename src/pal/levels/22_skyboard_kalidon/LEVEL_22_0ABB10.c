/* RAC5 role
 * Symbol: func_0ABB10
 * Name: UpdateSelectionGridMenu
 * Kind: descriptive
 * Subsystem: Menus / Selection grid
 * Confidence: medium
 * Behavior: Runs one frame of a paged selection menu. While the page scroll
 *   or the cursor move is active it only advances that transition with a
 *   smooth curve and marks it idle at the end. Otherwise two held buttons turn
 *   the preview angle, and the pressed buttons leave the menu, switch to state
 *   3, move the cursor over four rows with wrap-around, move over the five
 *   visible columns and scroll the page by 45 units, or confirm the choice. At
 *   the end it stores a percentage and calls the common menu update.
 * Evidence: The same globals are drawn by the following function in the
 *   module, which lists four rows of seven entries with scroll arrows and a
 *   value bar. func_079438 and func_0793E0 give the pressed and held buttons,
 *   func_0A4570 plays a menu sound and func_0005A8 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0AC780
 */

/* LEVEL_22.REL:0x0AC780 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_0015BE24;
extern int D_0015BE28;
extern float D_0015BE2C;
extern float D_0015BE30;
extern float D_0015BE34;
extern float D_0015BE38;
extern float D_0015BE3C;
extern int D_0015BE40;
extern int D_0015BE44;
extern int D_0015BE48;
extern int D_0015BE4C;
extern int D_0015BE50;
extern int D_0015BE54;
extern int D_0015BE58;
extern int D_0015BE5C;
extern float D_0015BE60;

extern float fabsf(float x);
extern float func_0005A8(void);
extern void func_016E40(int a, int b);
extern int func_0793E0(int mask);
extern unsigned int func_079438(int mask);
extern int func_096CC0(Rect *rect);
extern int func_09CD18(unsigned int text, Rect *rect, float scale);
extern int func_0A4570(int sound);
extern int func_0AAF30(int state);
extern void func_0ABA40(void);
extern void func_0ABA68(void);

static __inline__ int IsState(int state, int value)
{
    return state == value;
}

static __inline__ int IsNear(float a, float b)
{
    int near = 1;

    if (!(fabsf(a - b) <= 9.999999747378752e-06f)) {
        near = 0;
    }
    return near;
}

static __inline__ unsigned char HasReached(float t, float end)
{
    unsigned char near = IsNear(t, end);

    if (near) {
        return 1;
    }
    return 0;
}

static __inline__ int SmoothInt(int from, int to, float t)
{
    float square;

    if (t <= 0.0001f) {
        return from;
    }
    if (t >= 0.999f) {
        return to;
    }
    square = t * t;
    return (int)((float)(to - from) * (square * -2.0f * t + square * 3.0f)) + from;
}

static __inline__ float Smooth(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    square = t * t;
    return (*to - *from) * (square * -2.0f * t + square * 3.0f) + *from;
}

static __inline__ unsigned char StepInt(int *value, int from, int to, float *t, float step)
{
    *t += step;
    if (*t > 1.0f) {
        *t = 1.0f;
    }
    *value = SmoothInt(from, to, *t);
    return HasReached(*t, 1.0f);
}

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

void func_0ABB10(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_0015BE28, idle)) {
        switch (D_0015BE28) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_0015BE50, D_0015BE54, D_0015BE58, &D_0015BE34, D_0015BE3C)) {
                D_0015BE34 = 0.0f;
                D_0015BE28 = 2;
            }
            break;
        }
    } else if (!IsState(D_0015BE24, idle)) {
        switch (D_0015BE24) {
        case 0:
        case 1:
            D_0015BE34 += D_0015BE38;
            if (D_0015BE34 >= 1.0f) {
                D_0015BE40 = (int)Smooth(&D_0015BE2C, &D_0015BE30, D_0015BE34);
                D_0015BE34 = 0.0f;
                D_0015BE24 = 2;
            } else {
                D_0015BE40 = (int)Smooth(&D_0015BE2C, &D_0015BE30, D_0015BE34);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_079438(0x6B10);
        held = func_0793E0(0x6B10);
        if (held & 0x200) {
            D_0015BE60 += (0.10000000894069672f * STEP);
            WrapRange(&D_0015BE60, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_0015BE60 -= (0.10000000894069672f * STEP);
            WrapRange(&D_0015BE60, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0A4570(0);
            func_0A4570(7);
            func_016E40(4, 0);
        } else if (pressed & 0x1000) {
            func_0A4570(0);
            func_0A4570(7);
            func_0AAF30(3);
        } else if (pressed & 0x10) {
            D_0015BE2C = (float)D_0015BE40;
            D_0015BE44--;
            if (D_0015BE44 < 0) {
                D_0015BE44 = 3;
            }
            func_09CD18(D_0015BE44 + 0x159, &rect, 0.0f);
            D_0015BE30 = (float)func_096CC0(&rect);
            D_0015BE24 = 0;
            func_0A4570(8);
        } else if (pressed & 0x40) {
            D_0015BE2C = (float)D_0015BE40;
            D_0015BE44++;
            if (D_0015BE44 >= 4) {
                D_0015BE44 = 0;
            }
            func_09CD18(D_0015BE44 + 0x159, &rect, 0.0f);
            D_0015BE30 = (float)func_096CC0(&rect);
            D_0015BE24 = 1;
            func_0A4570(8);
        } else if (pressed & 0x80) {
            int selected = D_0015BE48 - 1;
            int row = selected + D_0015BE5C;

            D_0015BE48 = selected;
            if (selected < 0) {
                D_0015BE48 = 0;
                if (row >= 0) {
                    D_0015BE58 = D_0015BE50 - 45;
                    D_0015BE54 = D_0015BE50;
                    D_0015BE28 = 3;
                    D_0015BE5C--;
                    D_0015BE34 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_0015BE48 + 1;
            int row = selected + D_0015BE5C;

            D_0015BE48 = selected;
            if (selected >= 5) {
                D_0015BE48 = 4;
                if (row < 7) {
                    D_0015BE58 = D_0015BE50 + 45;
                    D_0015BE54 = D_0015BE50;
                    D_0015BE28 = 4;
                    D_0015BE5C++;
                    D_0015BE34 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0ABA68();
        }
    }
    D_0015BE4C = (int)((func_0005A8() + 0.001f) * 100.0f);
    func_0ABA40();
}
