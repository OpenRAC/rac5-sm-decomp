/* The divpad build produces 716 bytes for the 712-byte retail body and differs
 * from entry. Reopen when the depressed quartic intermediates and root store
 * order have been reconciled with the original register lifetimes. */
extern float func_122680(float a, float b, float c);
extern float sqrtf(float value);

int func_122928(float *roots, float cubic, float quadratic, float linear, float constant)
{
    float cubic_squared = cubic * cubic;
    float p = -0.375f * cubic_squared + quadratic;
    float q = 0.125f * (cubic * cubic_squared) - (0.5f * cubic) * quadratic + linear;
    float r = (-0.01171875f * (cubic_squared * cubic_squared) +
               (0.125f * cubic_squared) * quadratic) - (0.25f * cubic) * linear + constant;
    float z = func_122680(-0.5f * p, -r, (0.5f * r) * p - (0.125f * q) * q);
    float u = (z + z) - p;
    float u_squared = u;
    float v;
    float discr;
    float shift;
    float *next = roots;

    if (u < 2.384185791015625e-7f) {
        if (u < 0.0f)
            return 0;
        v = z * z - r;
        if (v < 0.0f)
            return 0;
        v = sqrtf(v);
        u = 0.0f;
        u_squared = 0.0f;
    } else {
        u = sqrtf(u);
        v = q * 0.5f / u;
    }

    shift = cubic * -0.25f;
    discr = u_squared - (z - v) * 4.0f;
    if (0.0f <= discr) {
        float root = sqrtf(discr);
        next = roots + 2;
        roots[1] = (u + root) * -0.5f + shift;
        roots[0] = (u - root) * -0.5f + shift;
    }
    discr = u_squared - (z + v) * 4.0f;
    if (0.0f <= discr) {
        float root = sqrtf(discr);
        *next++ = (u - root) * 0.5f + shift;
        *next++ = (u + root) * 0.5f + shift;
    }
    return next - roots;
}
