/* RAC5 role
 * Symbol: func_11DFE0
 * Name: UpdatePulses
 * Kind: descriptive
 * Subsystem: HUD / Animation
 * Confidence: medium
 * Behavior: Per-frame update of the pulse records of the current row
 *   (D_002E15F0) of one of two tables, chosen by func_1135E0. Records in mode
 *   2 or 4 get a rate from their time and period and their amount swings
 *   between 0.1333 and 1.0, turning around at each end; in mode 4 the pulse
 *   runs only in the first millisecond of a second. Then the shared level
 *   D_001B9714 is cleared while the counter D_001BA3A0 runs, or lowered by 6
 *   when one of two tests holds and raised by 6 otherwise, and kept between 0
 *   and 204.
 * Evidence: LEVEL_16:0x11DA48 claims slots in the same two tables with the
 *   same row index and counts. What the level is used for and the meaning of
 *   the modes are not known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11F218
 */

/* LEVEL_19.REL:0x11F218 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned char pad_00[8];
    int direction_08;
    unsigned char pad_0C[4];
    int mode_10;
    float amount_14;
    float time_18;
    float period_1C;
    unsigned char pad_20[4];
    unsigned char rising_24;
    unsigned char pad_25[3];
} Pulse;

extern unsigned int D_001D1120[];
extern unsigned int D_001D1138[];
extern Pulse D_001B9718[][8];
extern Pulse D_001B9D58[][8];
extern int D_002E15F0;
extern int D_001BA3A0;
extern int D_001B9714;

extern unsigned int func_1135E0(void);
extern unsigned int func_197EE0(float value);
extern int func_0A4430(void);
extern int func_0A32D0(void);

static __inline__ unsigned int GetCount(void)
{
    if (func_1135E0()) {
        return D_001D1138[D_002E15F0];
    }
    return D_001D1120[D_002E15F0];
}

static __inline__ Pulse *GetPulse(unsigned int i)
{
    if (func_1135E0()) {
        return &D_001B9D58[D_002E15F0][i];
    }
    return &D_001B9718[D_002E15F0][i];
}

/* Moves the amount up or down by one frame and turns around at 1.0 and at 0.1333. */
static __inline__ void Bounce(Pulse *p, float rate)
{
    unsigned char rising = p->rising_24;

    if (rising) {
        p->amount_14 += rate * (0.025000002f * STEP);
        if (p->amount_14 > 1.0f) {
            p->amount_14 = 1.0f;
            rising = 0;
            p->rising_24 = rising;
        }
    } else {
        p->amount_14 -= rate * (0.025000002f * STEP);
        if (p->amount_14 < 0.133300006f) {
            p->amount_14 = 0.133300006f;
            rising = 1;
            p->rising_24 = rising;
        }
    }
}

static __inline__ void Clamp(int *value, int low, int high)
{
    if (*value > high) {
        *value = high;
    }
    if (*value < low) {
        *value = low;
    }
}

void func_11DFE0(void)
{
    unsigned int count = GetCount();
    unsigned int i;

    for (i = 0; i < count; i++) {
        Pulse *item = GetPulse(i);
        float rate = 0.0f;

        if (item->mode_10 == 2) {
            if (item->direction_08 == 1) {
                rate = item->period_1C / item->time_18;
            } else if (item->direction_08 == 0) {
                rate = item->time_18 / item->period_1C * (8.0f * STEP);
            }
        } else if (item->mode_10 == 4) {
            float time = item->time_18;
            unsigned int seconds = func_197EE0(time * 0.001f);

            time -= (float)seconds * 1000.0f;
            if (seconds != 2 && time == 1.0f) {
                rate = time / item->period_1C * (8.0f * STEP);
            } else {
                item->rising_24 = 0;
                item->amount_14 = 1.0f;
            }
        }
        Bounce(item, rate);
    }
    if (D_001BA3A0 > 0) {
        D_001B9714 = 0;
        D_001BA3A0--;
    } else if (func_0A4430() || func_0A32D0()) {
        D_001B9714 -= 6;
    } else {
        D_001B9714 += 6;
    }
    Clamp(&D_001B9714, 0, 0xCC);
}
