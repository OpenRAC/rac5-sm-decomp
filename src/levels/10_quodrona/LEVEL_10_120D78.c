/* RAC5 role
 * Symbol: func_120D78
 * Name: SolveQuartic
 * Kind: descriptive
 * Subsystem: Math / Polynomials
 * Confidence: high
 * Behavior: Finds the real roots of x^4 + a x^3 + b x^2 + c x + d. It
 *   substitutes x - a/4, takes one root of the resolvent cubic, splits the
 *   quartic into two quadratics and solves both. Each quadratic with a
 *   non-negative discriminant adds two roots to the output array. Returns the
 *   number of stored roots: 0, 2 or 4.
 * Evidence: func_120AD0 returns a real root of a monic cubic, and the
 *   coefficients -3/8, 1/8, -3/256, 1/16 and -1/4 are those of the depressed
 *   quartic. Accepted callers loop over the returned count to find the
 *   earliest collision time.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x120D78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x120D78 */
extern float func_120AD0(float a, float b, float c);
extern float sqrtf(float x);

int func_120D78(float *roots, float a, float b, float c, float d)
{
    float *out;
    float a2;
    float p;
    float q;
    float r;
    float z;
    float u2;
    float u;
    float v;
    float disc;
    float shift;
    float v2;

    a2 = a * a;
    p = -0.375f * a2 + b;
    q = 0.125f * (a * a2) - 0.5f * a * b + c;
    r = -0.01171875f * (a2 * a2) + 0.0625f * a2 * b - 0.25f * a * c + d;
    z = func_120AD0(-0.5f * p, -r, 0.5f * r * p - 0.125f * q * q);
    u2 = z + z - p;
    if (u2 < 2.384185791015625e-07f) {
        if (u2 < 0.0f) {
            return 0;
        }
        v2 = z * z - r;
        if (v2 < 0.0f) {
            return 0;
        }
        u = 0.0f;
        u2 = 0.0f;
        v = sqrtf(v2);
    } else {
        u = sqrtf(u2);
        v = q * 0.5f / u;
    }
    out = roots;
    shift = -0.25f * a;
    disc = u2 - (z - v) * 4.0f;
    if (disc >= 0.0f) {
        float root = sqrtf(disc);

        roots[0] = (u - root) * -0.5f + shift;
        roots[1] = (u + root) * -0.5f + shift;
        out = roots + 2;
    }
    disc = u2 - (z + v) * 4.0f;
    if (disc >= 0.0f) {
        float root = sqrtf(disc);

        *out++ = (u - root) * 0.5f + shift;
        *out++ = (u + root) * 0.5f + shift;
    }
    return out - roots;
}
