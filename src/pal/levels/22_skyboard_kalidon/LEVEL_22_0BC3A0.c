/* RAC5 role
 * Symbol: func_0BC3A0
 * Name: FadeBetweenStreamBanks
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: When the selection changes, eases the output to zero in steps of 0.2 on the
 *   blend factor. Switches banks at the configured tick and starts restoring the output
 *   after eight ticks.
 * Evidence: func_029970 selects the bank indexed through D_00171690. The same ID is
 *   saved before func_0BBB60 refreshes the display.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0BD120
 */
typedef struct {
    unsigned char pad00[0xD0];
    int index;
} Item;
typedef struct {
    int id;
    int pad[3];
} Entry;
typedef struct {
    unsigned char pad00[0x1C7E];
    unsigned char b1C7E;
} Glob;

extern int D_00161FC8;
extern float D_00161FCC;
extern int D_00161FD0;
extern unsigned int D_00161FD8;
extern unsigned int D_00161FDC;
extern float D_00162014;
extern float D_00281CD0;
extern char D_00281CD8[];
extern Entry D_00171690[];
extern Glob *D_0015332C;

extern int func_0A88B0(char *);
extern void func_0BBA40(void);
extern void func_0BBB60(void);
extern void func_079200(int);
extern void func_029970(int, int);
extern int func_029AF8(void);

extern float fabsf(float);

static inline int approx(float a, float b)
{
    int r = 1;

    if (!(fabsf(a - b) <= 1.0e-05f))
        r = 0;
    return r;
}

static inline unsigned char reached(float t, float goal)
{
    unsigned char a = approx(t, goal);

    if (a)
        return 1;
    return 0;
}

static inline void blend(float *out, float t, float target)
{
    float v;

    if (t <= 1.0e-04f)
        v = target;
    else if (0.9990000128746033f <= t)
        v = 0.0f;
    else
        v = (0.0f - target) * (t * t * -2.0f * t + t * t * 3.0f) + target;
    *out = v;
}

static inline unsigned char fade_up(float *p, float *out, float target)
{
    *p = *p + 0.2f;
    if (*p > 1.0f)
        *p = 1.0f;
    blend(out, *p, target);
    return reached(*p, 1.0f);
}

static inline unsigned char fade_down(float *p, float *out, float target)
{
    *p = *p - 0.2f;
    if (*p < 0.0f)
        *p = 0.0f;
    blend(out, *p, target);
    return reached(*p, 0.0f);
}

void func_0BC3A0(void)
{
    int cur;
    int item;
    Entry *e;

    cur = D_00161FD0;
    item = func_0A88B0(D_00281CD8);
    if (item == 0)
        return;
    switch (D_00161FC8) {
    case 0:
        if (cur != item) {
            func_0BBA40();
            D_00161FC8 = 2;
            D_00161FCC = 0.0f;
        }
        break;
    case 2:
        if (fade_up(&D_00161FCC, &D_00281CD0, D_00162014)) {
            D_00161FD8 = 0;
            D_00161FC8 = 1;
            func_079200(0);
        }
        break;
    case 1:
        D_00161FD8++;
        if (D_00161FD8 == D_00161FDC) {
            e = &D_00171690[((Item *)item)->index];
            func_029970(e->id, 1);
            func_029AF8();
            D_0015332C->b1C7E = e->id;
        }
        if (D_00161FD8 >= 8) {
            D_00161FD0 = item;
            func_0BBB60();
            D_00161FC8 = 3;
            func_079200(0x200);
        }
        break;
    case 3:
        if (cur != item) {
            func_0BBA40();
            D_00161FC8 = 2;
        }
        if (fade_down(&D_00161FCC, &D_00281CD0, D_00162014))
            D_00161FC8 = 0;
        break;
    }
}
