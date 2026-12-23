/* RAC5 role
 * Symbol: func_001458
 * Name: SetCameraFovX
 * Kind: descriptive
 * Subsystem: Camera / Projection
 * Confidence: high
 * Behavior: Stores a new horizontal field of view in the current camera.
 *   When it differs from the stored one by more than 0.00001, the sine, cosine
 *   and tangent of half the angle are refreshed first.
 * Evidence: The accepted CAMERA_SetFov calls it with a converted angle, and
 *   the boot has the same body under the symbol CAMERA_SetFovX. The sine is
 *   taken from the cosine and gets the sign of the angle.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x001458; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x001458 */
typedef struct {
    char pad_00[0xF4];
    float fov_x;
    char pad_F8[8];
    float cosine;
    float sine;
    float tangent;
} Camera;

extern Camera *D_001C2648;
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int IsClose(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void func_001458(float angle)
{
    Camera *camera = D_001C2648;
    unsigned char same = IsClose(angle, camera->fov_x);
    if (!same) {
        SinCos(angle * 0.5f, &camera->sine, &camera->cosine);
        D_001C2648->tangent = D_001C2648->sine / D_001C2648->cosine;
    }
    D_001C2648->fov_x = angle;
}
