/* RAC5 role
 * Symbol: func_0137D0
 * Name: SteerTowardPointAndGetFacing
 * Kind: descriptive
 * Subsystem: Object movement / Heading
 * Confidence: high
 * Behavior: Normalizes the ground-plane offset from the object to a point,
 *   steps the object's heading toward it and returns the dot product of that
 *   direction with the object's facing.
 * Evidence: func_0138E0 steps two damped spring axes of the heading and
 *   normalizes the result. The facing is read at +0x20 and +0x28 after that
 *   call. An offset that is nearly zero is used without normalization.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0137D0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0137D0 */
typedef struct {
    char pad0[0x20];
    float vx;
    char pad1[4];
    float vz;
    char pad2[4];
    float x;
    char pad3[4];
    float z;
} Obj;
extern float sqrtf(float x);
extern void func_0138E0(Obj *o, float *vx, float *vz, float *target, float *k);

float func_0137D0(Obj *o, float *vx, float *vz, float *t, float *k)
{
    float v[3];
    float len2;
    float one = 1.0f;
    float len;
    v[0] = t[0] - o->x;
    v[1] = 0.0f;
    v[2] = t[2] - o->z;
    len2 = v[0] * v[0] + v[2] * v[2];
    if (!(len2 < 2.3841858e-07f)) {
        len = sqrtf(len2);
        len2 = one / len;
        v[0] = len2 * v[0];
        v[2] = len2 * v[2];
    }
    func_0138E0(o, vx, vz, v, k);
    return v[0] * o->vx + v[2] * o->vz;
}
