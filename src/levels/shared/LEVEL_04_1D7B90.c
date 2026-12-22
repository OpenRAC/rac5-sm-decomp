/* RAC5 role
 * Symbol: func_1D7B90
 * Name: AddPlanarImpulse
 * Kind: descriptive
 * Subsystem: Object movement / Planar velocity
 * Confidence: high
 * Behavior: Scales the stored planar direction by the stored speed, adds the
 *   supplied 2D vector and normalizes the sum. Stores its length as the new
 *   speed, or 0 when the sum is nearly zero.
 * Evidence: The speed at +0x04 multiplies both components before the
 *   addition and receives the returned length. The accepted caller spawns the
 *   object, passes a facing vector scaled by a speed, and passes further
 *   arguments that this function does not read.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D7B90, LEVEL_04.REL + 0x1D7F98,
 *   LEVEL_08.REL + 0x1FCB10 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_04.REL:0x1D7B90 */
struct S { float p0; float k; float v[2]; };
extern float sqrtf(float v);

static __inline__ float Norm2(float *v)
{
    float d2;
    float one = 1.0f;
    float len;

    d2 = v[0] * v[0] + v[1] * v[1];
    if (d2 < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(d2);
    d2 = one / len;
    v[0] = d2 * v[0];
    v[1] = d2 * v[1];
    return len;
}

void func_1D7B90(char *obj, int unused1, float *d, int unused3, int unused4)
{
    struct S *s;
    float *v;

    s = *(struct S **)(obj + 0x58);
    v = s->v;
    v[0] *= s->k;
    v[1] *= s->k;
    v[0] += d[0];
    v[1] += d[1];
    s->k = Norm2(v);
}
