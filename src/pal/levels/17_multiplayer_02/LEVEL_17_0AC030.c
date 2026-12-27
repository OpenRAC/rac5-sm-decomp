/* RAC5 role
 * Symbol: func_0AC030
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
 *   value bar. func_07A030 and func_079F80 give the pressed and held buttons,
 *   func_0A4590 plays a menu sound and func_0004A8 supplies the fraction shown
 *   as a percentage. What the entries are is not known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0ACCA8
 */

/* LEVEL_17.REL:0x0ACCA8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left, top, right, bottom;
} Rect;

extern int D_0019E124;
extern int D_0019E128;
extern float D_0019E12C;
extern float D_0019E130;
extern float D_0019E134;
extern float D_0019E138;
extern float D_0019E13C;
extern int D_0019E140;
extern int D_0019E144;
extern int D_0019E148;
extern int D_0019E14C;
extern int D_0019E150;
extern int D_0019E154;
extern int D_0019E158;
extern int D_0019E15C;
extern float D_0019E160;

extern float fabsf(float x);
extern float func_0004A8(void);
extern void func_018518(int a, int b);
extern int func_079F80(int mask);
extern unsigned int func_07A030(int mask);
extern int func_096238(Rect *rect);
extern int func_09C2F0(unsigned int text, Rect *rect, float scale);
extern int func_0A4590(int sound);
extern int func_0AB448(int state);
extern void func_0ABF60(void);
extern void func_0ABF88(void);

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

void func_0AC030(void)
{
    Rect rect;
    unsigned int pressed;
    unsigned int held;
    int idle = 2;

    if (!IsState(D_0019E128, idle)) {
        switch (D_0019E128) {
        case 2:
            break;
        case 3:
        case 4:
            if (StepInt(&D_0019E150, D_0019E154, D_0019E158, &D_0019E134, D_0019E13C)) {
                D_0019E134 = 0.0f;
                D_0019E128 = 2;
            }
            break;
        }
    } else if (!IsState(D_0019E124, idle)) {
        switch (D_0019E124) {
        case 0:
        case 1:
            D_0019E134 += D_0019E138;
            if (D_0019E134 >= 1.0f) {
                D_0019E140 = (int)Smooth(&D_0019E12C, &D_0019E130, D_0019E134);
                D_0019E134 = 0.0f;
                D_0019E124 = 2;
            } else {
                D_0019E140 = (int)Smooth(&D_0019E12C, &D_0019E130, D_0019E134);
            }
            break;
        case 2:
            break;
        }
    } else {
        pressed = func_07A030(0x6B10);
        held = func_079F80(0x6B10);
        if (held & 0x200) {
            D_0019E160 += (0.10000000894069672f * STEP);
            WrapRange(&D_0019E160, -3.1415927410125732f, 3.1415927410125732f);
        } else if (held & 0x100) {
            D_0019E160 -= (0.10000000894069672f * STEP);
            WrapRange(&D_0019E160, -3.1415927410125732f, 3.1415927410125732f);
        }
        if (pressed & 8) {
            func_0A4590(0);
            func_0A4590(7);
            func_018518(4, 0);
        } else if (pressed & 0x1000) {
            func_0A4590(0);
            func_0A4590(7);
            func_0AB448(3);
        } else if (pressed & 0x10) {
            D_0019E12C = (float)D_0019E140;
            D_0019E144--;
            if (D_0019E144 < 0) {
                D_0019E144 = 3;
            }
            func_09C2F0(D_0019E144 + 0x159, &rect, 0.0f);
            D_0019E130 = (float)func_096238(&rect);
            D_0019E124 = 0;
            func_0A4590(8);
        } else if (pressed & 0x40) {
            D_0019E12C = (float)D_0019E140;
            D_0019E144++;
            if (D_0019E144 >= 4) {
                D_0019E144 = 0;
            }
            func_09C2F0(D_0019E144 + 0x159, &rect, 0.0f);
            D_0019E130 = (float)func_096238(&rect);
            D_0019E124 = 1;
            func_0A4590(8);
        } else if (pressed & 0x80) {
            int selected = D_0019E148 - 1;
            int row = selected + D_0019E15C;

            D_0019E148 = selected;
            if (selected < 0) {
                D_0019E148 = 0;
                if (row >= 0) {
                    D_0019E158 = D_0019E150 - 45;
                    D_0019E154 = D_0019E150;
                    D_0019E128 = 3;
                    D_0019E15C--;
                    D_0019E134 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            int selected = D_0019E148 + 1;
            int row = selected + D_0019E15C;

            D_0019E148 = selected;
            if (selected >= 5) {
                D_0019E148 = 4;
                if (row < 7) {
                    D_0019E158 = D_0019E150 + 45;
                    D_0019E154 = D_0019E150;
                    D_0019E128 = 4;
                    D_0019E15C++;
                    D_0019E134 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0ABF88();
        }
    }
    D_0019E14C = (int)((func_0004A8() + 0.001f) * 100.0f);
    func_0ABF60();
}
