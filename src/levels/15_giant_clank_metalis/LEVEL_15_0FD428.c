/* RAC5 role
 * Symbol: func_0FD428
 * Name: RandomizeOscillation
 * Kind: inferred
 * Subsystem: Effects / Oscillation
 * Confidence: medium
 * Behavior: Chooses the parameters of a timed oscillation with a single
 *   random number. It interpolates a limit between the two given values, and a
 *   rate and a duration between the ranges of the preset. The phase, duration
 *   times rate, is rounded up to whole turns and stored together with the
 *   duration divided by the phase.
 * Evidence: rand is scaled by 1/2147483648 and the phase is rounded with
 *   ceilf in units of two pi. The accepted caller uses it only when the preset
 *   has a range and otherwise stores a limit of 1e30. The field names are
 *   inferred from the arithmetic.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FD428, LEVEL_21.REL + 0x0FD428; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FD428 */
typedef struct {
    char pad_00[0x34];
    float rateMin_34;
    float rateMax_38;
    float durationMin_3C;
    float durationMax_40;
} Preset;

typedef struct {
    char pad_00[0x24];
    float limit_24;
    float f_28;
    float timePerRadian_2C;
    float phase_30;
} Entry;

extern int rand(void);
extern float ceilf(float x);

void func_0FD428(Entry *entry, Preset *preset, float start, float end)
{
    float k = 4.656613e-10f;
    float rateMin = preset->rateMin_34;
    float durationMin = preset->durationMin_3C;
    float limitStep = (end - start) * k;
    float rateStep = (preset->rateMax_38 - rateMin) * k;
    float durationStep = (preset->durationMax_40 - durationMin) * k;
    float r = (float)rand();
    float duration = durationMin + durationStep * r;
    float rate = rateMin + rateStep * r;
    float limit = start + limitStep * r;
    float phase = ceilf(duration * rate * 0.15915494f) * 6.2831855f;

    entry->limit_24 = limit;
    entry->f_28 = 1.0f;
    entry->phase_30 = phase;
    entry->timePerRadian_2C = duration / phase;
}
