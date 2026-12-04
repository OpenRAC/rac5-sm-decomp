/* USA LEVEL_18.REL:0x15C9B8. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Matrix {
    Vec right;
    float right_w;
    Vec up;
    float up_w;
    Vec forward;
    float forward_w;
    Vec position;
    float position_w;
} Matrix;

extern float sqrtf(float);

static __inline__ float length_squared(Vec *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale_vec(Vec *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void normalize(Vec *v)
{
    float len_sq = length_squared(v);

    if (len_sq >= 2.3841858e-7f)
        scale_vec(v, 1.0f / sqrtf(len_sq));
}

static __inline__ void cross(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

typedef struct CameraState {
    char pad00[0x16C];
    float tilt;
    char pad170[0x38];
    Matrix frame;
} CameraState;

typedef struct Element {
    Matrix transform;
    char pad40[0x18];
    CameraState *state;
} Element;

extern Element *func_15C210(int id);
extern void func_102DB8(Vec *, Matrix *, Vec *);
extern float D_001D65B0;
extern float D_001D65B4;
extern float D_001D65B8;
extern Vec D_001CE2C8;

void func_15C9B8(char *owner)
{
    Element *element = func_15C210((int)owner);
    CameraState *state;
    Matrix *frame;
    Vec origin, direction, target;
    float y, horizontal_sq;
    float *clamped;

    if (!element)
        return;
    state = element->state;
    frame = &state->frame;

    origin.x = 10.0f;
    origin.y = 10.0f - state->tilt * 0.0f;
    origin.z = 0.0f;
    func_102DB8(&origin, &element->transform, &origin);

    y = state->tilt + D_001D65B8;
    if (!(D_001D65B0 <= y))
        clamped = &D_001D65B0;
    else if (!(y <= D_001D65B4))
        clamped = &D_001D65B4;
    else
        clamped = &y;
    direction.x = element->transform.right.x;
    direction.y = *clamped;
    direction.z = element->transform.right.z;
    horizontal_sq = direction.x * direction.x + direction.z * direction.z;
    if (horizontal_sq >= 2.3841858e-7f) {
        float factor = (1.0f - __builtin_fabsf(direction.y)) / sqrtf(horizontal_sq);

        direction.x *= factor;
        direction.z *= factor;
    }
    {
        float factor = 1.0f / sqrtf(length_squared(&direction));

        target.x = element->transform.position.x + factor * direction.x * 300.0f - origin.x;
        target.y = element->transform.position.y + factor * direction.y * 300.0f - origin.y;
        target.z = element->transform.position.z + factor * direction.z * 300.0f - origin.z;
    }
    normalize(&target);
    frame->position.x = origin.x;
    frame->position.y = origin.y;
    frame->position.z = origin.z;
    frame->forward.x = target.x;
    frame->forward.y = target.y;
    frame->forward.z = target.z;
    cross(&frame->right, &D_001CE2C8, &frame->forward);
    cross(&frame->up, &frame->forward, &frame->right);
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 876/936 bytes and 219 differing words. First difference at +0x4.
 * Recover angle clamping and cross-product component reload order.
 */
