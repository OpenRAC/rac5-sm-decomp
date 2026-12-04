/* USA Metalis, Dayni Moon and Quodrona, 284 bytes each. The pinned
 * route links 276 bytes, first difference +0x1C. Reopen with a control
 * that preserves the vector base in the scale arguments and the
 * translation-row initialization, then review each local matrix binding.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef union {
    float elements[16];
    struct {
        Vec4 x;
        Vec4 y;
        Vec4 z;
        Vec4 position;
    } axis;
} Mat4;

typedef struct {
    unsigned char pad00[0x7EC];
    Mat4 *linked_transform;
    Vec3 position;
    Vec3 scale;
} State;

typedef struct {
    Mat4 transform;
    unsigned char pad40[0x18];
    State *state;
} Obj;

extern void func_132058(Vec3 *dst, Mat4 *mat, Vec3 *position);
extern void func_132778(float *a, float *b, float *c, float x, float y, float z);
extern void func_1310E8(Mat4 *dst, Mat4 *first, Mat4 *second);

void func_1B2398(Obj *obj)
{
    Mat4 scale;
    State *state = obj->state;
    Mat4 *linked = state->linked_transform;
    Mat4 *transform = &obj->transform;

    if (linked != 0) {
        transform->elements[8] = linked->elements[8];
        transform->elements[9] = linked->elements[9];
        transform->elements[10] = linked->elements[10];
        transform->elements[11] = linked->elements[11];
        transform->elements[0] = linked->elements[0];
        transform->elements[1] = linked->elements[1];
        transform->elements[2] = linked->elements[2];
        transform->elements[3] = linked->elements[3];
        transform->elements[4] = linked->elements[4];
        transform->elements[5] = linked->elements[5];
        transform->elements[6] = linked->elements[6];
        transform->elements[7] = linked->elements[7];
        transform->elements[12] = linked->elements[12];
        transform->elements[13] = linked->elements[13];
        transform->elements[14] = linked->elements[14];
        transform->elements[15] = linked->elements[15];
        func_132058(&transform->axis.position.xyz,
                                                 state->linked_transform, &state->position);
        func_132778(&scale.elements[0], &scale.elements[4], &scale.elements[8],
                                       state->scale.x, state->scale.y, state->scale.z);
        scale.axis.z.w = 0.0f;
        scale.axis.y.w = 0.0f;
        scale.axis.x.w = 0.0f;
        scale.axis.position.xyz.x = 0.0f;
        scale.axis.position.w = 1.0f;
        scale.axis.position.xyz.y = 0.0f;
        scale.axis.position.xyz.z = 0.0f;
        func_1310E8(transform, &scale, transform);
    }
}
