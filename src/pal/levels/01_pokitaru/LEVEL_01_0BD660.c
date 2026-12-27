/* RAC5 role
 * Symbol: func_0BD660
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
 *   value bar. func_088020 and func_087FC8 give the pressed and held buttons,
 *   func_0B6020 plays a menu sound and func_000768 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0BE340
 */

/* LEVEL_01.REL:0x0BE340 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_001FCAA4;
extern int D_001FCAA8;
extern float D_001FCAAC;
extern float D_001FCAB0;
extern float D_001FCAB4;
extern float D_001FCAB8;
extern float D_001FCABC;
extern int D_001FCAC0;
extern int D_001FCAC4;
extern int D_001FCAC8;
extern int D_001FCACC;
extern int D_001FCAD0;
extern int D_001FCAD4;
extern int D_001FCAD8;
extern int D_001FCADC;
extern float D_001FCAE0;

extern float fabsf(float x);
extern float func_000768(void);
extern void func_01A828(int a, int b);
extern int func_087FC8(int mask);
extern unsigned int func_088020(int mask);
extern int func_0A86B0(Rect *rect);
extern int func_0AE708(unsigned int text, Rect *rect, float scale);
extern int func_0B6020(int sound);
extern int func_0BCA80(int state);
extern void func_0BD590(void);
extern void func_0BD5B8(void);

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

void func_0BD660(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_001FCAA8, idle)) {
        switch (D_001FCAA8) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_001FCAD0, D_001FCAD4, D_001FCAD8, &D_001FCAB4, D_001FCABC)) {
                D_001FCAB4 = 0.0f;
                D_001FCAA8 = 2;
            }
            break;
        }
    } else if (!IsState(D_001FCAA4, idle)) {
        switch (D_001FCAA4) {
        case 0:
        case 1:
            D_001FCAB4 += D_001FCAB8;
            if (D_001FCAB4 >= 1.0f) {
                D_001FCAC0 = (int)Smooth(&D_001FCAAC, &D_001FCAB0, D_001FCAB4);
                D_001FCAB4 = 0.0f;
                D_001FCAA4 = 2;
            } else {
                D_001FCAC0 = (int)Smooth(&D_001FCAAC, &D_001FCAB0, D_001FCAB4);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_088020(0x6B10);
        held = func_087FC8(0x6B10);
        if (held & 0x200) {
            D_001FCAE0 += (0.10000000894069672f * STEP);
            WrapRange(&D_001FCAE0, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_001FCAE0 -= (0.10000000894069672f * STEP);
            WrapRange(&D_001FCAE0, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0B6020(0);
            func_0B6020(7);
            func_01A828(4, 0);
        } else if (pressed & 0x1000) {
            func_0B6020(0);
            func_0B6020(7);
            func_0BCA80(3);
        } else if (pressed & 0x10) {
            D_001FCAAC = (float)D_001FCAC0;
            D_001FCAC4--;
            if (D_001FCAC4 < 0) {
                D_001FCAC4 = 3;
            }
            func_0AE708(D_001FCAC4 + 0x159, &rect, 0.0f);
            D_001FCAB0 = (float)func_0A86B0(&rect);
            D_001FCAA4 = 0;
            func_0B6020(8);
        } else if (pressed & 0x40) {
            D_001FCAAC = (float)D_001FCAC0;
            D_001FCAC4++;
            if (D_001FCAC4 >= 4) {
                D_001FCAC4 = 0;
            }
            func_0AE708(D_001FCAC4 + 0x159, &rect, 0.0f);
            D_001FCAB0 = (float)func_0A86B0(&rect);
            D_001FCAA4 = 1;
            func_0B6020(8);
        } else if (pressed & 0x80) {
            int selected = D_001FCAC8 - 1;
            int row = selected + D_001FCADC;

            D_001FCAC8 = selected;
            if (selected < 0) {
                D_001FCAC8 = 0;
                if (row >= 0) {
                    D_001FCAD8 = D_001FCAD0 - 45;
                    D_001FCAD4 = D_001FCAD0;
                    D_001FCAA8 = 3;
                    D_001FCADC--;
                    D_001FCAB4 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_001FCAC8 + 1;
            int row = selected + D_001FCADC;

            D_001FCAC8 = selected;
            if (selected >= 5) {
                D_001FCAC8 = 4;
                if (row < 7) {
                    D_001FCAD8 = D_001FCAD0 + 45;
                    D_001FCAD4 = D_001FCAD0;
                    D_001FCAA8 = 4;
                    D_001FCADC++;
                    D_001FCAB4 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0BD5B8();
        }
    }
    D_001FCACC = (int)((func_000768() + 0.001f) * 100.0f);
    func_0BD590();
}
