/* RAC5 role
 * Symbol: func_09DCA8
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
 *   value bar. func_06C700 and func_06C6A8 give the pressed and held buttons,
 *   func_096530 plays a menu sound and func_000550 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x09E8D8
 */

/* LEVEL_15.REL:0x09E8D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_00151724;
extern int D_00151728;
extern float D_0015172C;
extern float D_00151730;
extern float D_00151734;
extern float D_00151738;
extern float D_0015173C;
extern int D_00151740;
extern int D_00151744;
extern int D_00151748;
extern int D_0015174C;
extern int D_00151750;
extern int D_00151754;
extern int D_00151758;
extern int D_0015175C;
extern float D_00151760;

extern float fabsf(float x);
extern float func_000550(void);
extern void func_016A10(int a, int b);
extern int func_06C6A8(int mask);
extern unsigned int func_06C700(int mask);
extern int func_088F78(Rect *rect);
extern int func_08EFD0(unsigned int text, Rect *rect, float scale);
extern int func_096530(int sound);
extern int func_09D0C8(int state);
extern void func_09DBD8(void);
extern void func_09DC00(void);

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

void func_09DCA8(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_00151728, idle)) {
        switch (D_00151728) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_00151750, D_00151754, D_00151758, &D_00151734, D_0015173C)) {
                D_00151734 = 0.0f;
                D_00151728 = 2;
            }
            break;
        }
    } else if (!IsState(D_00151724, idle)) {
        switch (D_00151724) {
        case 0:
        case 1:
            D_00151734 += D_00151738;
            if (D_00151734 >= 1.0f) {
                D_00151740 = (int)Smooth(&D_0015172C, &D_00151730, D_00151734);
                D_00151734 = 0.0f;
                D_00151724 = 2;
            } else {
                D_00151740 = (int)Smooth(&D_0015172C, &D_00151730, D_00151734);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_06C700(0x6B10);
        held = func_06C6A8(0x6B10);
        if (held & 0x200) {
            D_00151760 += (0.10000000894069672f * STEP);
            WrapRange(&D_00151760, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_00151760 -= (0.10000000894069672f * STEP);
            WrapRange(&D_00151760, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_096530(0);
            func_096530(7);
            func_016A10(4, 0);
        } else if (pressed & 0x1000) {
            func_096530(0);
            func_096530(7);
            func_09D0C8(3);
        } else if (pressed & 0x10) {
            D_0015172C = (float)D_00151740;
            D_00151744--;
            if (D_00151744 < 0) {
                D_00151744 = 3;
            }
            func_08EFD0(D_00151744 + 0x159, &rect, 0.0f);
            D_00151730 = (float)func_088F78(&rect);
            D_00151724 = 0;
            func_096530(8);
        } else if (pressed & 0x40) {
            D_0015172C = (float)D_00151740;
            D_00151744++;
            if (D_00151744 >= 4) {
                D_00151744 = 0;
            }
            func_08EFD0(D_00151744 + 0x159, &rect, 0.0f);
            D_00151730 = (float)func_088F78(&rect);
            D_00151724 = 1;
            func_096530(8);
        } else if (pressed & 0x80) {
            int selected = D_00151748 - 1;
            int row = selected + D_0015175C;

            D_00151748 = selected;
            if (selected < 0) {
                D_00151748 = 0;
                if (row >= 0) {
                    D_00151758 = D_00151750 - 45;
                    D_00151754 = D_00151750;
                    D_00151728 = 3;
                    D_0015175C--;
                    D_00151734 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_00151748 + 1;
            int row = selected + D_0015175C;

            D_00151748 = selected;
            if (selected >= 5) {
                D_00151748 = 4;
                if (row < 7) {
                    D_00151758 = D_00151750 + 45;
                    D_00151754 = D_00151750;
                    D_00151728 = 4;
                    D_0015175C++;
                    D_00151734 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_09DC00();
        }
    }
    D_0015174C = (int)((func_000550() + 0.001f) * 100.0f);
    func_09DBD8();
}
