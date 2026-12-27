/* RAC5 role
 * Symbol: func_0BE9B0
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
 *   value bar. func_088388 and func_088330 give the pressed and held buttons,
 *   func_0B71F8 plays a menu sound and func_000530 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0BF690
 */

/* LEVEL_10.REL:0x0BF690 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_00205AA4;
extern int D_00205AA8;
extern float D_00205AAC;
extern float D_00205AB0;
extern float D_00205AB4;
extern float D_00205AB8;
extern float D_00205ABC;
extern int D_00205AC0;
extern int D_00205AC4;
extern int D_00205AC8;
extern int D_00205ACC;
extern int D_00205AD0;
extern int D_00205AD4;
extern int D_00205AD8;
extern int D_00205ADC;
extern float D_00205AE0;

extern float fabsf(float x);
extern float func_000530(void);
extern void func_019EA8(int a, int b);
extern int func_088330(int mask);
extern unsigned int func_088388(int mask);
extern int func_0A97C8(Rect *rect);
extern int func_0AF820(unsigned int text, Rect *rect, float scale);
extern int func_0B71F8(int sound);
extern int func_0BDDD0(int state);
extern void func_0BE8E0(void);
extern void func_0BE908(void);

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

void func_0BE9B0(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_00205AA8, idle)) {
        switch (D_00205AA8) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_00205AD0, D_00205AD4, D_00205AD8, &D_00205AB4, D_00205ABC)) {
                D_00205AB4 = 0.0f;
                D_00205AA8 = 2;
            }
            break;
        }
    } else if (!IsState(D_00205AA4, idle)) {
        switch (D_00205AA4) {
        case 0:
        case 1:
            D_00205AB4 += D_00205AB8;
            if (D_00205AB4 >= 1.0f) {
                D_00205AC0 = (int)Smooth(&D_00205AAC, &D_00205AB0, D_00205AB4);
                D_00205AB4 = 0.0f;
                D_00205AA4 = 2;
            } else {
                D_00205AC0 = (int)Smooth(&D_00205AAC, &D_00205AB0, D_00205AB4);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_088388(0x6B10);
        held = func_088330(0x6B10);
        if (held & 0x200) {
            D_00205AE0 += (0.10000000894069672f * STEP);
            WrapRange(&D_00205AE0, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_00205AE0 -= (0.10000000894069672f * STEP);
            WrapRange(&D_00205AE0, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0B71F8(0);
            func_0B71F8(7);
            func_019EA8(4, 0);
        } else if (pressed & 0x1000) {
            func_0B71F8(0);
            func_0B71F8(7);
            func_0BDDD0(3);
        } else if (pressed & 0x10) {
            D_00205AAC = (float)D_00205AC0;
            D_00205AC4--;
            if (D_00205AC4 < 0) {
                D_00205AC4 = 3;
            }
            func_0AF820(D_00205AC4 + 0x159, &rect, 0.0f);
            D_00205AB0 = (float)func_0A97C8(&rect);
            D_00205AA4 = 0;
            func_0B71F8(8);
        } else if (pressed & 0x40) {
            D_00205AAC = (float)D_00205AC0;
            D_00205AC4++;
            if (D_00205AC4 >= 4) {
                D_00205AC4 = 0;
            }
            func_0AF820(D_00205AC4 + 0x159, &rect, 0.0f);
            D_00205AB0 = (float)func_0A97C8(&rect);
            D_00205AA4 = 1;
            func_0B71F8(8);
        } else if (pressed & 0x80) {
            int selected = D_00205AC8 - 1;
            int row = selected + D_00205ADC;

            D_00205AC8 = selected;
            if (selected < 0) {
                D_00205AC8 = 0;
                if (row >= 0) {
                    D_00205AD8 = D_00205AD0 - 45;
                    D_00205AD4 = D_00205AD0;
                    D_00205AA8 = 3;
                    D_00205ADC--;
                    D_00205AB4 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_00205AC8 + 1;
            int row = selected + D_00205ADC;

            D_00205AC8 = selected;
            if (selected >= 5) {
                D_00205AC8 = 4;
                if (row < 7) {
                    D_00205AD8 = D_00205AD0 + 45;
                    D_00205AD4 = D_00205AD0;
                    D_00205AA8 = 4;
                    D_00205ADC++;
                    D_00205AB4 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0BE908();
        }
    }
    D_00205ACC = (int)((func_000530() + 0.001f) * 100.0f);
    func_0BE8E0();
}
