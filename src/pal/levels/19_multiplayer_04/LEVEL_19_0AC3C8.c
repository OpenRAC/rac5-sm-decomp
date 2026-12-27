/* RAC5 role
 * Symbol: func_0AC3C8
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
 *   value bar. func_079AA0 and func_0799F0 give the pressed and held buttons,
 *   func_0A4928 plays a menu sound and func_0004A8 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0AD040
 */

/* LEVEL_19.REL:0x0AD040 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_001ABCA4;
extern int D_001ABCA8;
extern float D_001ABCAC;
extern float D_001ABCB0;
extern float D_001ABCB4;
extern float D_001ABCB8;
extern float D_001ABCBC;
extern int D_001ABCC0;
extern int D_001ABCC4;
extern int D_001ABCC8;
extern int D_001ABCCC;
extern int D_001ABCD0;
extern int D_001ABCD4;
extern int D_001ABCD8;
extern int D_001ABCDC;
extern float D_001ABCE0;

extern float fabsf(float x);
extern float func_0004A8(void);
extern void func_018898(int a, int b);
extern int func_0799F0(int mask);
extern unsigned int func_079AA0(int mask);
extern int func_0965D0(Rect *rect);
extern int func_09C688(unsigned int text, Rect *rect, float scale);
extern int func_0A4928(int sound);
extern int func_0AB7E0(int state);
extern void func_0AC2F8(void);
extern void func_0AC320(void);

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

void func_0AC3C8(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_001ABCA8, idle)) {
        switch (D_001ABCA8) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_001ABCD0, D_001ABCD4, D_001ABCD8, &D_001ABCB4, D_001ABCBC)) {
                D_001ABCB4 = 0.0f;
                D_001ABCA8 = 2;
            }
            break;
        }
    } else if (!IsState(D_001ABCA4, idle)) {
        switch (D_001ABCA4) {
        case 0:
        case 1:
            D_001ABCB4 += D_001ABCB8;
            if (D_001ABCB4 >= 1.0f) {
                D_001ABCC0 = (int)Smooth(&D_001ABCAC, &D_001ABCB0, D_001ABCB4);
                D_001ABCB4 = 0.0f;
                D_001ABCA4 = 2;
            } else {
                D_001ABCC0 = (int)Smooth(&D_001ABCAC, &D_001ABCB0, D_001ABCB4);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_079AA0(0x6B10);
        held = func_0799F0(0x6B10);
        if (held & 0x200) {
            D_001ABCE0 += (0.10000000894069672f * STEP);
            WrapRange(&D_001ABCE0, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_001ABCE0 -= (0.10000000894069672f * STEP);
            WrapRange(&D_001ABCE0, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0A4928(0);
            func_0A4928(7);
            func_018898(4, 0);
        } else if (pressed & 0x1000) {
            func_0A4928(0);
            func_0A4928(7);
            func_0AB7E0(3);
        } else if (pressed & 0x10) {
            D_001ABCAC = (float)D_001ABCC0;
            D_001ABCC4--;
            if (D_001ABCC4 < 0) {
                D_001ABCC4 = 3;
            }
            func_09C688(D_001ABCC4 + 0x159, &rect, 0.0f);
            D_001ABCB0 = (float)func_0965D0(&rect);
            D_001ABCA4 = 0;
            func_0A4928(8);
        } else if (pressed & 0x40) {
            D_001ABCAC = (float)D_001ABCC0;
            D_001ABCC4++;
            if (D_001ABCC4 >= 4) {
                D_001ABCC4 = 0;
            }
            func_09C688(D_001ABCC4 + 0x159, &rect, 0.0f);
            D_001ABCB0 = (float)func_0965D0(&rect);
            D_001ABCA4 = 1;
            func_0A4928(8);
        } else if (pressed & 0x80) {
            int selected = D_001ABCC8 - 1;
            int row = selected + D_001ABCDC;

            D_001ABCC8 = selected;
            if (selected < 0) {
                D_001ABCC8 = 0;
                if (row >= 0) {
                    D_001ABCD8 = D_001ABCD0 - 45;
                    D_001ABCD4 = D_001ABCD0;
                    D_001ABCA8 = 3;
                    D_001ABCDC--;
                    D_001ABCB4 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_001ABCC8 + 1;
            int row = selected + D_001ABCDC;

            D_001ABCC8 = selected;
            if (selected >= 5) {
                D_001ABCC8 = 4;
                if (row < 7) {
                    D_001ABCD8 = D_001ABCD0 + 45;
                    D_001ABCD4 = D_001ABCD0;
                    D_001ABCA8 = 4;
                    D_001ABCDC++;
                    D_001ABCB4 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0AC320();
        }
    }
    D_001ABCCC = (int)((func_0004A8() + 0.001f) * 100.0f);
    func_0AC2F8();
}
