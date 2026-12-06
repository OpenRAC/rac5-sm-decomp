/* Smooth the direction toward a target and refresh the right and up vectors. */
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
    char pad60[0xC0 - 0x60];
    Vec3 position;
    char padCC[0x224 - 0xCC];
    Vec3 target_forward;
    char pad230[0x23C - 0x230];
    float smoothing;
} Object;

extern char D_002F3D98[];
extern void func_10D358(Object *object, Vec3 *target);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

void func_10D440(Object *object, Vec3 *target)
{
    char *basis = D_002F3D98;
    Vec3 *forward = &object->forward;

    func_10D358(object, target);
    func_0E5BB8(forward, &object->smoothing, &object->target_forward, 0.1666666716337204f, 0.8464816808700562f);
    func_0EB9C8(&object->right, &object->up, forward, (Vec3 *)(basis + 0xC), &object->right);
}
