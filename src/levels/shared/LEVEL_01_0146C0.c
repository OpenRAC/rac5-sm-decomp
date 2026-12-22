/* RAC5 role
 * Symbol: func_0146C0
 * Name: BuildHorizontalDirection
 * Kind: descriptive
 * Subsystem: Vector math / Direction
 * Confidence: high
 * Behavior: Writes a direction with zero height. Uses the negated vector
 *   when one is given, else the offset to a position, else the normalized
 *   ground-plane offset to another object, else the object's own facing.
 * Evidence: The arguments are tested in that order. Positions are read at
 *   +0x30 and the facing at +0x20 and +0x28. Only the offset to another object
 *   is normalized.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0146C0, LEVEL_02.REL + 0x015108,
 *   LEVEL_03.REL + 0x0145C0 and 5 more placements of this source; 8 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0146C0 */
extern float sqrtf(float x);

static __inline__ void Sub3(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void NormXZ(float *v)
{
    float len2;
    float one = 1.0f;
    float len;

    len2 = v[0] * v[0] + v[2] * v[2];
    if (len2 < 2.384185791015625e-07f) {
        return;
    }
    len = sqrtf(len2);
    len2 = one / len;
    v[0] = len2 * v[0];
    v[2] = len2 * v[2];
}

void func_0146C0(float *out, char *obj, float *to, float *neg, char *other)
{
    if (neg != 0) {
        out[0] = -neg[0];
        out[1] = -neg[1];
        out[2] = -neg[2];
    } else if (to != 0) {
        Sub3(out, to, (float *)(obj + 0x30));
    } else if (other != 0) {
        Sub3(out, (float *)(other + 0x30), (float *)(obj + 0x30));
        NormXZ(out);
    } else {
        out[0] = *(float *)(obj + 0x20);
        out[2] = *(float *)(obj + 0x28);
    }
    out[1] = 0.0f;
}
