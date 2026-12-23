/* RAC5 role
 * Symbol: func_0B4F50
 * Name: HUDHELP_Update
 * Kind: descriptive
 * Subsystem: HUD / Help box
 * Confidence: high
 * Behavior: Runs the help box of the given slot for one frame. The state
 *   byte selects the step: ease the width open, ease the height open, count
 *   the display frames down, ease the height closed, and ease the width
 *   closed, after which the state is -1. When the display time ends it clears
 *   one byte flag, sets another and plays sound 2 if the first was set. For
 *   any other state it sets the slot value in D_002052E0 to 1. It returns
 *   nothing.
 * Evidence: The accepted function at 0x0B3750 fills the same slot tables
 *   D_00331060, D_002052D0, D_002052F8 and D_00205300 when a message is
 *   queued, and func_0B71F8 plays a global sound by index. func_01ADF0
 *   restarts the idle timer. The similar function in OpenRAC/rac-sac-decomp,
 *   for a single box, is named HUDHELP_Update. What D_002052E0 scales is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B4F50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B4F50 */
typedef struct HudHelpBox {
    float time;         /* 0x00 progress of the current ease */
    float width;        /* 0x04 */
    float height;       /* 0x08 */
    signed char state;  /* 0x0C negative while hidden */
} HudHelpBox;

extern HudHelpBox D_00331060[];
extern int D_002052D0[];            /* frames left on screen */
extern float D_002052E0[];
extern unsigned char D_002052F8[];
extern unsigned char D_00205300[];

extern void func_01ADF0(void);
extern int func_0B71F8(int sound);
extern float fabsf(float x);

/* Eases from a to b, slow at both ends. */
static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.999f) {
        return *b;
    }
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ int IsEqual(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char EaseIn(float *value, float *time, float from, float to, float step)
{
    unsigned char done;

    *time += step;
    if (*time > 1.0f) {
        *time = 1.0f;
    }
    *value = SmoothStep(&from, &to, *time);
    done = IsEqual(*time, 1.0f);
    if (done) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned char EaseOut(float *value, float *time, float from, float to, float step)
{
    unsigned char done;

    *time -= step;
    if (*time < 0.0f) {
        *time = 0.0f;
    }
    *value = SmoothStep(&from, &to, *time);
    done = IsEqual(*time, 0.0f);
    if (done) {
        return 1;
    }
    return 0;
}

void func_0B4F50(int index)
{
    switch (D_00331060[index].state) {
    case 0:
        func_01ADF0();
        if (EaseIn(&D_00331060[index].width, &D_00331060[index].time, 0.0f, 1.0f, 1.0f / 6.0f)) {
            D_00331060[index].state = 1;
            D_00331060[index].time = 0.0f;
        }
        break;
    case 1:
        if (EaseIn(&D_00331060[index].height, &D_00331060[index].time, 0.1f, 1.0f, 1.0f / 4.5f)) {
            D_00331060[index].state = 2;
        }
        break;
    case 2:
        if (--D_002052D0[index] == 0) {
            D_00331060[index].state = 3;
            D_00331060[index].time = 0.0f;
            if (D_00205300[index]) {
                D_002052F8[index] = 1;
                D_00205300[index] = 0;
                func_0B71F8(2);
            }
        }
        break;
    case 3:
        if (EaseIn(&D_00331060[index].height, &D_00331060[index].time, 1.0f, 0.1f, 1.0f / 4.5f)) {
            D_00331060[index].time = 1.0f;
            D_00331060[index].state = 4;
        }
        break;
    case 4:
        if (EaseOut(&D_00331060[index].width, &D_00331060[index].time, 0.0f, 1.0f, 1.0f / 6.0f)) {
            D_00331060[index].state = -1;
        }
        break;
    default:
        D_002052E0[index] = 1.0f;
        break;
    }
}
