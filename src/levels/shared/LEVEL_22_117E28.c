/* RAC5 role
 * Symbol: func_117E28
 * Name: ComputeStepRates
 * Kind: descriptive
 * Subsystem: Skyboard race / Animation rates
 * Confidence: medium
 * Behavior: Takes twice the length of two direction vectors of the state
 *   record. The first value divided by 3 and rounded is limited to the range 1
 *   to 40 and halved to give a step count. The record receives the first value
 *   divided by 0.75, the second divided by 15.5, the step count, and the
 *   second value divided by the first value per step.
 * Evidence: The vectors are at 0x30 and 0x48 and the results at 0xA4 to 0xB0
 *   of the record reached through 0x58. The named imports sqrtf and floorf are
 *   used for the lengths and the rounding, and the limits come from sums with
 *   absolute differences. What the two vectors describe is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x117E28, LEVEL_23.REL + 0x141180; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_22.REL:0x117E28 */
struct St {
    char pad_00[0x30];
    float v_30[3];
    char pad_3C[0x48 - 0x3C];
    float v_48[3];
    char pad_54[0xA4 - 0x54];
    float f_A4;
    float f_A8;
    float f_AC;
    float f_B0;
};

struct Obj {
    char pad_00[0x58];
    struct St *p_58;
};

extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);

static __inline__ float Length(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static __inline__ float Round(float v)
{
    return floorf(v + 0.5f);
}

void func_117E28(struct Obj *o)
{
    struct St *s;
    float a;
    float b;
    float fl;
    float t;
    float m;

    s = o->p_58;
    a = Length(s->v_30) * 2.0f;
    b = Length(s->v_48) * 2.0f;
    fl = Round(a / 3.0f);
    t = (fl + 1.0f) + fabsf(1.0f - fl);
    m = ((t + 40.0f) - fabsf(40.0f - t)) * 0.25f;
    s->f_AC = a / 0.75f;
    s->f_B0 = b / 15.5f;
    s->f_A4 = m;
    s->f_A8 = b / (a / m);
}
