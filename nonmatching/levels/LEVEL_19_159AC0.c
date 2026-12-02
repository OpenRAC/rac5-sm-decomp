/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_19.REL:159AC0 580/516 B, 143 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Check whether the stack matrix was copied by constituent vectors or populated in place.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x84];
    Matrix saved;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    State *state;
    char pad5C[8];
    unsigned int flags;
} Object;

extern unsigned int D_001A55C4, D_001BEFDC;
extern void func_15A030(Object *, float);
extern void func_08BEE8(Vec3 *, unsigned int, int, int, float, float);
extern void func_1052A8(float *, float *, float *, float, float, float);
extern void func_104488(Matrix *, const Matrix *, const Matrix *);

static __inline__ void copyVector(Vec4 *dst, const Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ void copyMatrix(Matrix *dst, const Matrix *src)
{
    copyVector(&dst->forward, &src->forward);
    copyVector(&dst->right, &src->right);
    copyVector(&dst->up, &src->up);
    copyVector(&dst->position, &src->position);
}

void func_159AC0(Object *object, float step)
{
    State *state = object->state;
    Matrix scale;
    Vec3 point;

    copyMatrix(&object->matrix, &state->saved);
    func_15A030(object, step);
    if (!(object->flags & 0x20)) {
        point.x = object->matrix.position.x;
        point.y = object->matrix.position.y;
        point.z = object->matrix.position.z;
        point.y += 0.75f;
        D_001A55C4 = 0xFFFFFFFFu;
        func_08BEE8(&point, D_001BEFDC, 0x6645BB8D, 0, 3.0f, 3.0f);
    }
    copyMatrix(&state->saved, &object->matrix);

    func_1052A8(&scale.right.x, &scale.up.x, &scale.forward.x, 2.0f, 2.0f, 2.0f);
    scale.forward.w = 0.0f;
    scale.position.w = 1.0f;
    scale.up.w = 0.0f;
    scale.right.w = 0.0f;
    scale.position.x = 0.0f;
    scale.position.y = 0.0f;
    scale.position.z = 0.0f;
    func_104488(&object->matrix, &scale, &object->matrix);
}
