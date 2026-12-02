/* USA Metalis, Dayni Moon and Treehouse, 292 bytes each. The pinned
 * route links 272 bytes, differing by 59 words starting at +0x38.
 * Reopen with a compiler control for the byte-valued epsilon tests and
 * the component loads across the forward-axis and cross-product stores.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Axis;

typedef struct {
    Axis right;
    Axis up;
    Axis forward;
} Obj;

static __inline__ unsigned char axis_component_equal(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

void func_1C5498(Obj *obj, const Axis *direction)
{
    Axis *forward = &obj->forward;
    Axis *up;
    unsigned char equal = 0;

    if (axis_component_equal(forward->x, direction->x)
        && axis_component_equal(forward->y, direction->y)
        && axis_component_equal(forward->z, direction->z))
        equal = 1;
    if (equal)
        return;

    forward->x = direction->x;
    forward->y = direction->y;
    forward->z = direction->z;
    up = &obj->up;
    obj->right.x = up->y * forward->z - up->z * forward->y;
    obj->right.y = up->z * forward->x - up->x * forward->z;
    obj->right.z = up->x * forward->y - up->y * forward->x;
}
