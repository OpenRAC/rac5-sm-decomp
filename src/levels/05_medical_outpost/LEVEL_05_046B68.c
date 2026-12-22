/* RAC5 role
 * Symbol: func_046B68
 * Name: AlignToFlatDirection
 * Kind: descriptive
 * Subsystem: Movement / Orientation
 * Confidence: high
 * Behavior: Rebuilds the three axes of an object from the X and Z of its
 *   stored direction, with the forward axis kept level. It then copies the
 *   three axes and the position to the matrix the object points to.
 * Evidence: The right axis is the normalized cross product of the vector
 *   D_00206D88 and the forward axis. All sixteen values of the matrix at the
 *   start of the object are written to the linked matrix; the owner of that
 *   matrix is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x046B68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x046B68 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad_40[0x1C0];
    Vec4 direction;
    char pad_210[0x38C];
    Matrix *linked;
} Object;

extern Vec4 D_00206D88;
extern float sqrtf(float x);

static __inline__ void Normalize3(Vec4 *v)
{
    float length;
    float scale;

    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 2.384185791015625e-07f) {
        return;
    }
    length = sqrtf(length);
    scale = 1.0f / length;
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Cross3(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

void func_046B68(Object *object)
{
    Matrix *linked;

    object->matrix.forward.x = object->direction.x;
    object->matrix.forward.y = object->matrix.forward.w = 0.0f;
    object->matrix.forward.z = object->direction.z;
    Normalize3(&object->matrix.forward);
    Cross3(&object->matrix.right, &D_00206D88, &object->matrix.forward);
    object->matrix.right.w = 0.0f;
    Normalize3(&object->matrix.right);
    Cross3(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
    object->matrix.up.w = 0.0f;
    linked = object->linked;
    linked->forward.x = object->matrix.forward.x;
    linked->forward.y = object->matrix.forward.y;
    linked->forward.z = object->matrix.forward.z;
    linked->forward.w = object->matrix.forward.w;
    linked->right.x = object->matrix.right.x;
    linked->right.y = object->matrix.right.y;
    linked->right.z = object->matrix.right.z;
    linked->right.w = object->matrix.right.w;
    linked->up.x = object->matrix.up.x;
    linked->up.y = object->matrix.up.y;
    linked->up.z = object->matrix.up.z;
    linked->up.w = object->matrix.up.w;
    linked->position.x = object->matrix.position.x;
    linked->position.y = object->matrix.position.y;
    linked->position.z = object->matrix.position.z;
    linked->position.w = object->matrix.position.w;
}
