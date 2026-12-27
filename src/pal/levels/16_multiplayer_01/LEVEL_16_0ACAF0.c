/* RAC5 role
 * Symbol: func_0ACAF0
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
 *   value bar. func_0795B8 and func_079508 give the pressed and held buttons,
 *   func_0A50B0 plays a menu sound and func_0004A8 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0AD768
 */

/* LEVEL_16.REL:0x0AD768 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_001AAB24;
extern int D_001AAB28;
extern float D_001AAB2C;
extern float D_001AAB30;
extern float D_001AAB34;
extern float D_001AAB38;
extern float D_001AAB3C;
extern int D_001AAB40;
extern int D_001AAB44;
extern int D_001AAB48;
extern int D_001AAB4C;
extern int D_001AAB50;
extern int D_001AAB54;
extern int D_001AAB58;
extern int D_001AAB5C;
extern float D_001AAB60;

extern float fabsf(float x);
extern float func_0004A8(void);
extern void func_018B98(int a, int b);
extern int func_079508(int mask);
extern unsigned int func_0795B8(int mask);
extern int func_096D40(Rect *rect);
extern int func_09CDF8(unsigned int text, Rect *rect, float scale);
extern int func_0A50B0(int sound);
extern int func_0ABF08(int state);
extern void func_0ACA20(void);
extern void func_0ACA48(void);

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

void func_0ACAF0(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_001AAB28, idle)) {
        switch (D_001AAB28) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_001AAB50, D_001AAB54, D_001AAB58, &D_001AAB34, D_001AAB3C)) {
                D_001AAB34 = 0.0f;
                D_001AAB28 = 2;
            }
            break;
        }
    } else if (!IsState(D_001AAB24, idle)) {
        switch (D_001AAB24) {
        case 0:
        case 1:
            D_001AAB34 += D_001AAB38;
            if (D_001AAB34 >= 1.0f) {
                D_001AAB40 = (int)Smooth(&D_001AAB2C, &D_001AAB30, D_001AAB34);
                D_001AAB34 = 0.0f;
                D_001AAB24 = 2;
            } else {
                D_001AAB40 = (int)Smooth(&D_001AAB2C, &D_001AAB30, D_001AAB34);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_0795B8(0x6B10);
        held = func_079508(0x6B10);
        if (held & 0x200) {
            D_001AAB60 += (0.10000000894069672f * STEP);
            WrapRange(&D_001AAB60, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_001AAB60 -= (0.10000000894069672f * STEP);
            WrapRange(&D_001AAB60, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0A50B0(0);
            func_0A50B0(7);
            func_018B98(4, 0);
        } else if (pressed & 0x1000) {
            func_0A50B0(0);
            func_0A50B0(7);
            func_0ABF08(3);
        } else if (pressed & 0x10) {
            D_001AAB2C = (float)D_001AAB40;
            D_001AAB44--;
            if (D_001AAB44 < 0) {
                D_001AAB44 = 3;
            }
            func_09CDF8(D_001AAB44 + 0x159, &rect, 0.0f);
            D_001AAB30 = (float)func_096D40(&rect);
            D_001AAB24 = 0;
            func_0A50B0(8);
        } else if (pressed & 0x40) {
            D_001AAB2C = (float)D_001AAB40;
            D_001AAB44++;
            if (D_001AAB44 >= 4) {
                D_001AAB44 = 0;
            }
            func_09CDF8(D_001AAB44 + 0x159, &rect, 0.0f);
            D_001AAB30 = (float)func_096D40(&rect);
            D_001AAB24 = 1;
            func_0A50B0(8);
        } else if (pressed & 0x80) {
            int selected = D_001AAB48 - 1;
            int row = selected + D_001AAB5C;

            D_001AAB48 = selected;
            if (selected < 0) {
                D_001AAB48 = 0;
                if (row >= 0) {
                    D_001AAB58 = D_001AAB50 - 45;
                    D_001AAB54 = D_001AAB50;
                    D_001AAB28 = 3;
                    D_001AAB5C--;
                    D_001AAB34 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_001AAB48 + 1;
            int row = selected + D_001AAB5C;

            D_001AAB48 = selected;
            if (selected >= 5) {
                D_001AAB48 = 4;
                if (row < 7) {
                    D_001AAB58 = D_001AAB50 + 45;
                    D_001AAB54 = D_001AAB50;
                    D_001AAB28 = 4;
                    D_001AAB5C++;
                    D_001AAB34 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0ACA48();
        }
    }
    D_001AAB4C = (int)((func_0004A8() + 0.001f) * 100.0f);
    func_0ACA20();
}
