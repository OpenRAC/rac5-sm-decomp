/* RAC5 role
 * Symbol: func_0057F0
 * Name: BuildOffsetViewPoint
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Writes the end point of a camera line. func_005788 first
 *   computes the view direction from two points, a third vector and a scale.
 *   The function then adds the forward axis of the camera times its forward
 *   offset to the base point, and the normalized cross product of that axis
 *   and the direction times the side offset.
 * Evidence: The camera record is read through D_0019C15C, with the forward
 *   axis at 0x60 and the two offsets at 0x288 and 0x28C. The obstruction test
 *   calls this function twice with two camera distances. func_005788 subtracts
 *   a scaled vector from the second point.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0057F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0057F0 */
typedef struct Cam {
    char pad_00[0x60];
    float fwd[3];
    char pad_6C[0x21C];
    float dist;
    float side;
} Cam;

extern Cam *D_0019C15C[1];
extern float sqrtf(float x);
extern void func_005788(int a, int b, float *dir, float scale);

static __inline__ void Cross(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Norm(float *v)
{
    float inv;

    inv = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] = inv * v[0];
    v[1] = inv * v[1];
    v[2] = inv * v[2];
}

static __inline__ void AddScaled(float *o, float *a, float *b, float s)
{
    o[0] = a[0] + b[0] * s;
    o[1] = a[1] + b[1] * s;
    o[2] = a[2] + b[2] * s;
}

void func_0057F0(float *out, int a, float *base, int b, float *dir, float scale)
{
    float c[3];

    func_005788(a, b, dir, scale);
    Cross(c, D_0019C15C[0]->fwd, dir);
    Norm(c);
    AddScaled(out, base, D_0019C15C[0]->fwd, D_0019C15C[0]->dist);
    AddScaled(out, out, c, D_0019C15C[0]->side);
}
