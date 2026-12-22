/* RAC5 role
 * Symbol: func_0EB6D0
 * Name: TransformToScaledAxes
 * Kind: descriptive
 * Subsystem: Math / Matrix
 * Confidence: high
 * Behavior: Projects a vector on the three axis rows of a matrix and divides
 *   each part by the squared length of the first axis, which removes a uniform
 *   scale. Writes the three parts to the output. The fourth argument is not
 *   read.
 * Evidence: The three rows are 12 bytes apart. A caller turns a push vector
 *   into the axes of a view matrix and passes 0 as the fourth argument.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0EB6D0, LEVEL_21.REL + 0x0EB6D0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0EB6D0 */
void func_0EB6D0(float *out, float *a, float *w, int unused)
{
    float *r1;
    float *r2;
    float inv;
    float n2;
    float t0;
    float t1;
    float t2;

    r1 = a + 3;
    r2 = a + 6;
    n2 = a[0] * a[0] + a[1] * a[1] + a[2] * a[2];
    inv = 1.0f / n2;
    t0 = (w[0] * a[0] + w[1] * a[1] + w[2] * a[2]) * inv;
    t1 = (w[0] * r1[0] + w[1] * r1[1] + w[2] * r1[2]) * inv;
    t2 = (w[0] * r2[0] + w[1] * r2[1] + w[2] * r2[2]) * inv;
    out[0] = t0;
    out[1] = t1;
    out[2] = t2;
}
