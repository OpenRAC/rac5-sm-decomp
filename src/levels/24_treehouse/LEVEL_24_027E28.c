/* RAC5 role
 * Symbol: func_027E28
 * Name: UpdateGroundMotionTracker
 * Kind: descriptive
 * Subsystem: Object movement / Motion tracking
 * Confidence: medium
 * Behavior: Measures the ground displacement from the stored X and Z to the
 *   new position. Stores the distance, its change, the heading change wrapped
 *   to one half turn and the change of that value, each limited by its own row
 *   of the settings table. Then advances four pairs of filter values with the
 *   last two numbers of each row and saves the new position and heading. The
 *   heading is kept when the point has hardly moved.
 * Evidence: The heading comes from atan2f on the unit displacement, and a
 *   squared distance below 0.00000024 counts as no movement. Each settings row
 *   holds a lower limit, an upper limit and two coefficients. The measured
 *   values are not fed into the filter pairs here; who reads them and what the
 *   filters drive are unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x027E28; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x027E28 */
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fabsf(float x);

static __inline__ float Clamp(float v, float *r)
{
    float *res;
    float *hi;

    res = &v;
    hi = r + 1;
    if (v < r[0])
        res = r;
    else if (*hi < v)
        res = hi;
    return *res;
}

static __inline__ int IsSmall(float v)
{
    int r = 1;

    if (!(fabsf(v) <= 9.999999747378752e-06f))
        r = 0;
    return r;
}

static __inline__ float Norm2(float *v)
{
    float d2;
    float one = 1.0f;
    float len;
    float r;
    float x;
    float z;

    d2 = v[0] * v[0] + v[1] * v[1];
    if (d2 < 2.384185791015625e-07f)
        return 0.0f;
    len = sqrtf(d2);
    d2 = one / len;
    v[0] = d2 * v[0];
    v[1] = d2 * v[1];
    return len;
}

void func_027E28(float *p, float *q, float *t)
{
    float dir[2];
    float dist;
    float ang;
    float dd;
    float da;
    float db;
    float a;
    float a1;
    float a2;
    float a3;
    float a4;
    float b1;
    float b2;
    float b3;
    float b4;
    unsigned char small;
    float *c1;
    float *c2;
    float *c3;

    dir[0] = q[0] - p[0];
    dir[1] = q[2] - p[1];
    dist = Norm2(dir);
    ang = p[2];
    dd = dist - p[3];
    small = IsSmall(dist);
    if (!small)
        ang = atan2f(dir[1], dir[0]);
    da = ang - p[2];
    if (da > 3.1415927410125732f)
        da -= 6.2831854820251465f;
    else if (da < -3.1415927410125732f)
        da += 6.2831854820251465f;
    db = da - p[5];
    p[3] = Clamp(dist, t);
    p[4] = Clamp(dd, t + 4);
    p[5] = Clamp(da, t + 8);
    p[6] = Clamp(db, t + 12);
    c1 = t + 4;
    c2 = t + 8;
    c3 = t + 12;
    a1 = (p[11] + p[7] * t[2]) * t[3];
    b1 = a1 + p[7] * t[3];
    p[11] = a1 - b1 * t[2];
    p[7] = b1;
    a2 = (p[12] + p[8] * c1[2]) * c1[3];
    b2 = a2 + p[8] * c1[3];
    p[12] = a2 - b2 * c1[2];
    p[8] = b2;
    a3 = (p[13] + p[9] * c2[2]) * c2[3];
    b3 = a3 + p[9] * c2[3];
    p[13] = a3 - b3 * c2[2];
    p[9] = b3;
    a4 = (p[14] + p[10] * c3[2]) * c3[3];
    b4 = a4 + p[10] * c3[3];
    p[14] = a4 - b4 * c3[2];
    p[10] = b4;
    p[0] = q[0];
    a = q[2];
    p[2] = ang;
    p[1] = a;
}
