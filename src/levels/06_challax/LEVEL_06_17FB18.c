/* RAC5 role
 * Symbol: func_17FB18
 * Name: PickRingOffsetAndSprayPosition
 * Kind: descriptive
 * Subsystem: Effects / Random placement
 * Confidence: medium
 * Behavior: Writes two vectors. The first is the anchor D_00206D28 plus a
 *   random point on a horizontal circle of radius 0.1, with the height set to
 *   0.1. For the second a random direction is built on the unit sphere, then x
 *   and z are replaced by the anchor D_00206D08 plus a tenth of the first
 *   vector, so only the y part of the random direction remains.
 * Evidence: The angles come from rand scaled to a full turn, with cosf, sinf
 *   and sqrtf. The body at 0x17F868 of the same level has the same steps with
 *   a scale of 0.75. The first parameter is not read and the effect that uses
 *   the two vectors is not identified.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17FB18; one complete USA placement
 */

/* LEVEL_06.REL:0x17FB18 */
typedef struct V3 { float x; float y; float z; } V3;

extern V3 D_00206D28;
extern V3 D_00206D08;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* The sibling at 0x17F868 uses the same step with 0.75: its height is 0.075. */
static __inline__ void ScaleRing(float *a, float scale)
{
    a[0] = a[0] * scale;
    a[1] = 0.1f * scale;
    a[2] = a[2] * scale;
}

void func_17FB18(int unused, float *a, float *b)
{
    float ang;
    float phi;
    float c;
    float s;
    float t;

    ang = (float)rand() * 4.656612873077393e-10f;
    ang = ang + ang;
    ang = ang * 3.1415927410125732f;
    a[0] = cosf(ang);
    a[2] = sinf(ang);
    a[0] = D_00206D28.x + a[0] * 0.1f;
    a[2] = D_00206D28.z + a[2] * 0.1f;
    ScaleRing(a, 1.0f);
    b[2] = (float)rand() * 9.313225746154785e-10f - 1.0f;
    phi = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(phi);
    s = Sqrt(1.0f - c * c);
    if (phi < 0.0f) s = -s;
    t = Sqrt(1.0f - b[2] * b[2]);
    b[0] = c * t;
    b[1] = s * t;
    b[0] = D_00206D08.x + a[0] * 0.1f;
    b[2] = D_00206D08.z + a[2] * 0.1f;
}
