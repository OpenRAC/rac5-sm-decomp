/* RAC5 role
 * Symbol: func_121A28
 * Name: BuildDirectionOnCone
 * Kind: descriptive
 * Subsystem: Math / Vector
 * Confidence: high
 * Behavior: Builds a unit vector whose cosine with the input axis is the
 *   third argument, turned around that axis by the angle in the fourth
 *   argument. The sine is taken from the cosine with its sign following the
 *   angle. It uses the X and Z components of the axis to build the
 *   perpendicular part, or the Y and Z components when that sum of squares is
 *   below about 2.4e-7.
 * Evidence: The perpendicular part is scaled by sqrt((1 - a*a) / t) and
 *   added to the axis scaled by a, which is the standard cone direction
 *   formula; cosf and sqrtf are the named library imports.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x121A28, LEVEL_02.REL + 0x127D70,
 *   LEVEL_03.REL + 0x11FC30 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x121A28 */
extern float cosf(float x);
extern float sqrtf(float x);

void func_121A28(float *out, float *v, float a, float b)
{
    float c;
    float s;
    float x;
    float y;
    float z;
    float t;
    float dx;
    float dy;
    float dz;
    float r;
    float square;

    c = cosf(b);
    square = 1.0f - c * c;
    s = sqrtf(square);
    if (b < 0.0f) {
        s = -s;
    }
    x = v[0];
    y = v[1];
    z = v[2];
    t = x * x + z * z;
    if (t > 2.384185791015625e-7f) {
        dx = s * x * y - c * z;
        dy = -s * t;
        dz = s * y * z + c * x;
    } else {
        t = y * y + z * z;
        dx = c * t;
        dy = s * z - c * x * y;
        dz = -s * y - c * x * z;
    }
    square = (1.0f - a * a) / t;
    r = sqrtf(square);
    out[0] = dx * r + a * x;
    out[1] = dy * r + a * y;
    out[2] = dz * r + a * z;
}
