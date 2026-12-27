/* RAC5 role
 * Symbol: func_104A40
 * Name: SmoothReturnOrientation
 * Kind: descriptive
 * Subsystem: Giant Clank / Thrown part
 * Confidence: high
 * Behavior: Smooths the returning part's forward direction toward its target for 1/25
 *   second and rebuilds its right and up vectors.
 * Evidence: UpdateReturningPart uses this routine. The basis builder takes the smoothed
 *   direction, a shared reference and the previous right vector.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x105C70
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x3C];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    char pad60[0x254 - 0x60];
    Vec3 target_forward;
    char pad260[0x274 - 0x260];
    float smoothing;
} Object;

extern float D_002ED188;
extern char D_002F3D98[];

extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

void func_104A40(void *value)
{
    Object *object = value;
    Vec3 *forward = &object->forward;
    char *basis = D_002F3D98;
    func_0E5BB8(forward, &object->smoothing, &object->target_forward, (1.0f / 25.0f), D_002ED188);
    func_0EB9C8(&object->right, &object->up, forward, (Vec3 *)(basis + 0xC), &object->right);
}
