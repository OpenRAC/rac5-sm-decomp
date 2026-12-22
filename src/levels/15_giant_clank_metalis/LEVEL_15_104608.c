/* RAC5 role
 * Symbol: func_104608
 * Name: AimDirectionWithLimits
 * Kind: descriptive
 * Subsystem: Vector math / Aiming
 * Confidence: high
 * Behavior: Rotates a direction into the reference frame D_002F3D98 and
 *   reads its yaw and pitch. The yaw difference from yaw0 is wrapped to the
 *   range -pi to pi and limited to limYaw either way, and the pitch is limited
 *   to limPitch either way. The unit direction for the two limited angles is
 *   rotated back and stored in the object at offset 0x254.
 * Evidence: func_0EB788 rotates a vector by the transpose of a 3x3 matrix
 *   and func_0EA938 applies a matrix to a vector. The sine and cosine products
 *   are the usual yaw and pitch direction formula. The object at offset 0x254
 *   is taken to be an aim vector from its use only.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x104608, LEVEL_21.REL + 0x104608; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x104608 */
typedef struct {
    float x;
    float y;
    float z;
} V3;

extern float D_002F3D98[];

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_0EB788(V3 *out, float *m, V3 *v, int flag);
extern void func_0EB1F8(float *yaw, float *pitch, V3 *dir);
extern void func_0EA938(V3 *out, float *m, V3 *v);

static __inline__ float Wrap(float a)
{
    if (a > 3.1415927f) {
        a = a - 6.2831855f;
    } else if (a < -3.1415927f) {
        a = a + 6.2831855f;
    }
    return a;
}

static __inline__ float ClampSym(float x, float lim)
{
    float t;
    float l2;

    t = (x - lim) + fabsf(lim + x);
    l2 = lim + lim;
    return ((t + l2) - fabsf(l2 - t)) * 0.25f;
}

static __inline__ float SinFromCos(float a, float c)
{
    float ss = sqrtf(1.0f - c * c);

    if (a < 0.0f) {
        ss = -ss;
    }
    return ss;
}
static __inline__ void DirFromAngles(V3 *out, float yaw, float pitch)
{
    float c1;
    float s1;
    float c2;
    float s2;

    c1 = cosf(yaw);
    s1 = SinFromCos(yaw, c1);
    c2 = cosf(pitch);
    s2 = SinFromCos(pitch, c2);
    out->x = c2 * s1;
    out->z = c2 * c1;
    out->y = -s2;
}

void func_104608(float yaw0, float limYaw, float limPitch, char *obj, V3 *dir)
{
    V3 v;
    float *m;
    float ang[2];
    float d;

    m = D_002F3D98;
    func_0EB788(&v, m, dir, 0);
    func_0EB1F8(&ang[0], &ang[1], &v);
    d = Wrap(ang[0] - yaw0);
    ang[0] = Wrap(ClampSym(d, limYaw) + yaw0);
    ang[1] = ClampSym(ang[1], limPitch);
    DirFromAngles(&v, ang[0], ang[1]);
    func_0EA938((V3 *)(obj + 0x254), m, &v);
}
