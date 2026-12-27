/* RAC5 role
 * Symbol: func_1405A0
 * Name: ActivateAgentsGrenade
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Seeds motion with one fifth of the original third basis vector, sets the
 *   timer to 0.36 and halves all three basis vectors. Stores 250 on the grenade and
 *   returns success.
 * Evidence: The AgentsGrenade activation callback applies the 30/25 factor before
 *   scaling the model. The purpose of the 250 limit is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x141880
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

static __inline__ void ScaleTo3(float *d, float *s, float k)
{
    d[0] = s[0] * k;
    d[1] = s[1] * k;
    d[2] = s[2] * k;
}

static __inline__ void Scale3(float *v, float k)
{
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
}

int func_1405A0(float *object)
{
    float *rec = *(float **)((char *)object + 0x58);

    ScaleTo3(rec, object + 8, (0.16666667f * STEP));
    rec[4] = 0.36f;
    *(unsigned char *)(rec + 5) = 0;
    Scale3(object, 0.5f);
    Scale3(object + 4, 0.5f);
    Scale3(object + 8, 0.5f);
    object[0x1C] = 250.0f;
    return 1;
}
