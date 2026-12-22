/* RAC5 role
 * Symbol: func_10B2B8
 * Name: BuildBasisAroundDirection
 * Kind: descriptive
 * Subsystem: Vector math / Basis
 * Confidence: high
 * Behavior: Expresses a direction in the reference basis D_002F3D68 and
 *   builds three orthonormal axes that keep it. When its third component
 *   exceeds 0.9 in size the direction becomes the third axis; otherwise it
 *   becomes the second or first axis, whichever component is larger, negated
 *   when needed, and the remaining axes come from cross products with the
 *   reference third axis, one of them normalized.
 * Evidence: func_0EB788 transforms a vector by a matrix and func_0EB9C8
 *   completes a basis from a forward vector with a reference and an alternate
 *   up vector. The camera or object system that uses the result is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10B2B8, LEVEL_21.REL + 0x10B2B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10B2B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

extern Basis D_002F3D68;

extern float fabsf(float x);
extern float sqrtf(float x);
extern void func_0EB788(float *out, float *matrix, float *in, int flag);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(Vec3 *out, Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float inverse = 1.0f / length;

    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

void func_10B2B8(Basis *out, Vec3 *direction)
{
    Vec3 local;
    Basis *reference = &D_002F3D68;

    func_0EB788(&local.x, &reference->right.x, &direction->x, 0);
    if (fabsf(local.z) > 0.9f) {
        func_0EB9C8(&out->right, &out->up, direction, &reference->up, &reference->right);
        Copy(&out->forward, direction);
        return;
    }
    if (fabsf(local.y) > fabsf(local.x)) {
        if (local.y < 0.0f) {
            Negate(&out->up, direction);
        } else {
            out->up = *direction;
        }
        Cross(&out->right, &reference->forward, &out->up);
        Normalize(&out->right);
    } else {
        if (local.x > 0.0f) {
            Negate(&out->right, direction);
        } else {
            out->right = *direction;
        }
        Cross(&out->up, &out->right, &reference->forward);
        Normalize(&out->up);
    }
    Cross(&out->forward, &out->right, &out->up);
}
