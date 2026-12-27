/* RAC5 role
 * Symbol: func_0B6F28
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
 *   value bar. func_0812C0 and func_081268 give the pressed and held buttons,
 *   func_0AF8B0 plays a menu sound and func_0005A8 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B7BA8
 */

/* LEVEL_24.REL:0x0B7BA8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_001CD724;
extern int D_001CD728;
extern float D_001CD72C;
extern float D_001CD730;
extern float D_001CD734;
extern float D_001CD738;
extern float D_001CD73C;
extern int D_001CD740;
extern int D_001CD744;
extern int D_001CD748;
extern int D_001CD74C;
extern int D_001CD750;
extern int D_001CD754;
extern int D_001CD758;
extern int D_001CD75C;
extern float D_001CD760;

extern float fabsf(float x);
extern float func_0005A8(void);
extern void func_018E18(int a, int b);
extern int func_081268(int mask);
extern unsigned int func_0812C0(int mask);
extern int func_0A1F28(Rect *rect);
extern int func_0A7F80(unsigned int text, Rect *rect, float scale);
extern int func_0AF8B0(int sound);
extern int func_0B6348(int state);
extern void func_0B6E58(void);
extern void func_0B6E80(void);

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

void func_0B6F28(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_001CD728, idle)) {
        switch (D_001CD728) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_001CD750, D_001CD754, D_001CD758, &D_001CD734, D_001CD73C)) {
                D_001CD734 = 0.0f;
                D_001CD728 = 2;
            }
            break;
        }
    } else if (!IsState(D_001CD724, idle)) {
        switch (D_001CD724) {
        case 0:
        case 1:
            D_001CD734 += D_001CD738;
            if (D_001CD734 >= 1.0f) {
                D_001CD740 = (int)Smooth(&D_001CD72C, &D_001CD730, D_001CD734);
                D_001CD734 = 0.0f;
                D_001CD724 = 2;
            } else {
                D_001CD740 = (int)Smooth(&D_001CD72C, &D_001CD730, D_001CD734);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_0812C0(0x6B10);
        held = func_081268(0x6B10);
        if (held & 0x200) {
            D_001CD760 += (0.10000000894069672f * STEP);
            WrapRange(&D_001CD760, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_001CD760 -= (0.10000000894069672f * STEP);
            WrapRange(&D_001CD760, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            func_018E18(4, 0);
        } else if (pressed & 0x1000) {
            func_0AF8B0(0);
            func_0AF8B0(7);
            func_0B6348(3);
        } else if (pressed & 0x10) {
            D_001CD72C = (float)D_001CD740;
            D_001CD744--;
            if (D_001CD744 < 0) {
                D_001CD744 = 3;
            }
            func_0A7F80(D_001CD744 + 0x159, &rect, 0.0f);
            D_001CD730 = (float)func_0A1F28(&rect);
            D_001CD724 = 0;
            func_0AF8B0(8);
        } else if (pressed & 0x40) {
            D_001CD72C = (float)D_001CD740;
            D_001CD744++;
            if (D_001CD744 >= 4) {
                D_001CD744 = 0;
            }
            func_0A7F80(D_001CD744 + 0x159, &rect, 0.0f);
            D_001CD730 = (float)func_0A1F28(&rect);
            D_001CD724 = 1;
            func_0AF8B0(8);
        } else if (pressed & 0x80) {
            int selected = D_001CD748 - 1;
            int row = selected + D_001CD75C;

            D_001CD748 = selected;
            if (selected < 0) {
                D_001CD748 = 0;
                if (row >= 0) {
                    D_001CD758 = D_001CD750 - 45;
                    D_001CD754 = D_001CD750;
                    D_001CD728 = 3;
                    D_001CD75C--;
                    D_001CD734 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_001CD748 + 1;
            int row = selected + D_001CD75C;

            D_001CD748 = selected;
            if (selected >= 5) {
                D_001CD748 = 4;
                if (row < 7) {
                    D_001CD758 = D_001CD750 + 45;
                    D_001CD754 = D_001CD750;
                    D_001CD728 = 4;
                    D_001CD75C++;
                    D_001CD734 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0B6E80();
        }
    }
    D_001CD74C = (int)((func_0005A8() + 0.001f) * 100.0f);
    func_0B6E58();
}
