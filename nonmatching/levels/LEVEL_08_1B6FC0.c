/* USA LEVEL_08.REL 0x1B6FC0.
 * Profile gnu-ee-trial-divpad linked 764/780 bytes.
 * 100 differing words, starting at +0x40.
 * Next trial. Trace the constructor's transform and vector lifetimes to explain
 * the early frame mismatch and remaining 16 bytes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 velocity;
    float elapsed_step;
    float axis[3];
    float spin;
} ShrapnelState;

typedef struct O07C670 O07C670;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
} Basis;

typedef union {
    Basis basis;
    float matrix[16];
} Transform;

typedef struct {
    Transform transform;
    char pad45[5];
    unsigned char mode;
    char pad58[0x12];
    ShrapnelState *state;
    char pad64[8];
    unsigned int flags;
    unsigned int color;
    char pad70[4];
    float lifetime;
} Shrapnel;

typedef struct {
    float restitution;
    float fade_start;
    float gravity;
} ShrapnelSettings;

extern float D_0026F55C;
extern ShrapnelSettings D_002704C8;
extern void func_0845F8(O07C670 *object, int notify);
extern void func_135320(void *out, float *axis, float angle);
extern void func_136C80(float *out, float *matrix, float *rotation);
extern void func_1B7E10(char *object);
extern float sqrtf(float);
extern float fabsf(float);

static inline void normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(length2);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

void func_1B6FC0(Shrapnel *object)
{
    ShrapnelState *state = object->state;
    float life = object->lifetime - state->elapsed_step;
    float rotation[9];

    object->lifetime = life;
    if (life <= 0.0f || object->transform.basis.position.y < D_0026F55C - 10.0f) {
        func_0845F8((O07C670 *)object, 1);
    } else {
        float fade_start = D_002704C8.fade_start;

        if (life < fade_start) {
            object->flags |= 0x08000000;
            object->color = (unsigned int)(int)(life * 255.0f / fade_start) << 24
                          | 0x00FFFFFF;
        }
        if (object->mode == 0) {
            float spin = state->spin;
            if (fabsf(spin) > 0.0001f) {
                func_135320(rotation, state->axis, spin);
                func_136C80(object->transform.matrix, object->transform.matrix, rotation);
            }

            state->velocity.y -= D_002704C8.gravity;
            object->transform.basis.position.x += state->velocity.x;
            object->transform.basis.position.y += state->velocity.y;
            object->transform.basis.position.z += state->velocity.z;
            func_1B7E10((char *)object);

            normalize(&object->transform.basis.forward);
            normalize(&object->transform.basis.up);
            object->transform.basis.right.x = object->transform.basis.up.y * object->transform.basis.forward.z - object->transform.basis.up.z * object->transform.basis.forward.y;
            object->transform.basis.right.y = object->transform.basis.up.z * object->transform.basis.forward.x - object->transform.basis.up.x * object->transform.basis.forward.z;
            object->transform.basis.right.z = object->transform.basis.up.x * object->transform.basis.forward.y - object->transform.basis.up.y * object->transform.basis.forward.x;
        }
    }
}
