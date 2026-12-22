/* RAC5 role
 * Symbol: func_011EA8
 * Name: MixCameraShakeState
 * Kind: descriptive
 * Subsystem: Camera / Shake
 * Confidence: medium
 * Behavior: Calls func_011B58, then for each of the two cameras scales the
 *   stored offset and velocity by the global scale, multiplies each component
 *   pair by the 2x2 matrix, and stores them back divided by the scale. It
 *   makes that camera current, adds the offset to it with func_000F70 and
 *   passes the length of the velocity to func_099A30. At the end camera 0 is
 *   current again and the scale is reset to 1.0.
 * Evidence: A neighbouring function resets the same record D_001FB470 to
 *   scale 1.0 and two zeroed vector pairs; func_000E08 is the camera selection
 *   function and func_000F70 adds a vector to the current camera. The meaning
 *   of offset and velocity is inferred from the pairwise 2x2 update.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x011EA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x011EA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 offset[2];
    Vec3 velocity[2];
    float mix[4];
    char pad40[0x124];
    float scale;
} CameraShake;

extern CameraShake D_001FB470;

extern float sqrtf(float x);
extern void func_011B58(void);
extern void func_000E08(unsigned int camera);
extern void func_000F70(Vec3 *v);
extern void func_099A30(float value, int index);

static __inline__ void Scale(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Turn(float *x, float *y, float *m)
{
    float a = *x;
    float b = *y;

    *x = m[0] * a + m[1] * b;
    *y = m[2] * a + m[3] * b;
}

void func_011EA8(void)
{
    float v[2][4];
    float scale;
    float inverse;
    unsigned int i;
    int k;

    func_011B58();
    scale = D_001FB470.scale;
    inverse = 1.0f / scale;
    for (i = 0; i < 2; i++) {
        Scale((Vec3 *)v[0], &D_001FB470.offset[i], scale);
        Scale((Vec3 *)v[1], &D_001FB470.velocity[i], scale);
        for (k = 0; k < 3; k++)
            Turn(&v[0][k], &v[1][k], D_001FB470.mix);
        Scale(&D_001FB470.offset[i], (Vec3 *)v[0], inverse);
        Scale(&D_001FB470.velocity[i], (Vec3 *)v[1], inverse);
        func_000E08(i);
        func_000F70(&D_001FB470.offset[i]);
        func_099A30(Length(&D_001FB470.velocity[i]), i);
    }
    func_000E08(0);
    D_001FB470.scale = 1.0f;
}
