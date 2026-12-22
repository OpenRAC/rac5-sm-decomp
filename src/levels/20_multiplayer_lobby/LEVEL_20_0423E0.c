/* RAC5 role
 * Symbol: func_0423E0
 * Name: UpdateSecondaryMatrix
 * Kind: descriptive
 * Subsystem: Hero / Orientation
 * Confidence: medium
 * Behavior: Refreshes the matrix at +0x40 of the object. When func_056C68
 *   reports a special mode the matrix is copied from +0xE18; when bit 52 of
 *   the flag word is set and the stored normal is not close to vertical, the
 *   normal is normalised and an orthonormal basis is built around it, with the
 *   position taken from the main matrix. With a nearly vertical normal, or in
 *   state 0x1F, the matrix of the linked object at +0x59C is copied; otherwise
 *   the main matrix is copied.
 * Evidence: func_0DD148 is the accepted routine that builds a right and up
 *   pair from a forward vector and reference up vectors, and func_056F50
 *   returns the address of the matrix at +0xE18. The meaning of the special
 *   mode and of state 0x1F is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0423E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0423E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
    Vec4 pos;
} Matrix;

typedef struct {
    Matrix matrix;
    Matrix ground_matrix;
    char pad_080[0x80];
    short state;
    char pad_102[0x1A6];
    Vec3 normal;
    char pad_2B4[0x2E8];
    Matrix *linked;
    char pad_5A0[0x3C0];
    unsigned long long flags;
} Obj;

extern int func_056C68(char *object);
extern char *func_056F50(char *object);
extern void func_0DD148(Vec3 *out_right, Vec3 *out_up, Vec3 *forward, Vec3 *up, Vec3 *alternate);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Copy3(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void Normalize3(Vec3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void SetPoint(Vec4 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 1.0f;
}

static __inline__ void CopyMatrix(Matrix *dst, Matrix *src)
{
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
}

void func_0423E0(Obj *obj)
{
    Vec3 *normal;

    if (func_056C68((char *)obj)) {
        CopyMatrix(&obj->ground_matrix, (Matrix *)func_056F50((char *)obj));
    } else if ((int)(obj->flags >> 52) & 1) {
        if (fabsf(obj->normal.y) < 0.99f) {
            normal = &obj->normal;
            Normalize3(normal);
            func_0DD148((Vec3 *)&obj->ground_matrix.right, (Vec3 *)&obj->ground_matrix.up, normal,
                        (Vec3 *)&obj->matrix.up, (Vec3 *)&obj->matrix.right);
            Copy3((Vec3 *)&obj->ground_matrix.forward, normal);
            SetPoint(&obj->ground_matrix.pos, (Vec3 *)&obj->matrix.pos);
        } else {
            CopyMatrix(&obj->ground_matrix, obj->linked);
        }
    } else if (obj->state == 0x1F) {
        CopyMatrix(&obj->ground_matrix, obj->linked);
    } else {
        CopyMatrix(&obj->ground_matrix, &obj->matrix);
    }
}
