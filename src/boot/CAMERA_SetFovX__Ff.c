/* RAC5 role
 * Symbol: CAMERA_SetFovX__Ff
 * Name: CAMERA_SetFovX
 * Kind: recovered
 * Subsystem: Graphics / Projection
 * Confidence: high
 * Behavior: Stores a new horizontal field of view in the current camera.
 *   When it differs from the stored one by more than 0.00001, the sine, cosine
 *   and tangent of half the angle are refreshed first.
 * Evidence: The boot symbol table names this address. CAMERA_SetFov calls it
 *   with a converted angle through camera_current. The sine is taken from the
 *   cosine and gets the sign of the angle.
 * Scope: SCUS_976.15, BOOT 0x01E68CB8, one placement
 */

/* USA boot 0x01E68CB8, 280 bytes. */
typedef struct {
    unsigned char unknown[0xF4];
    float fov_x;
    float fov;
    float field_FC;
    float cosine;
    float sine;
    float tangent;
} tCAMERA;

extern tCAMERA *camera_current;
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

void CAMERA_SetFovX__Ff(float fov_x)
{
    tCAMERA *camera = camera_current;
    unsigned char same = IsClose(fov_x, camera->fov_x);

    if (!same) {
        SinCos(fov_x * 0.5f, &camera->sine, &camera->cosine);
        camera_current->tangent = camera_current->sine / camera_current->cosine;
    }
    camera_current->fov_x = fov_x;
}
