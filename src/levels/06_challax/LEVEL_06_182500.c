/* RAC5 role
 * Symbol: func_182500
 * Name: MedicTurretUpdateJoints
 * Kind: inferred
 * Subsystem: Objects / Medic turret
 * Confidence: medium
 * Behavior: Joint callback of the medic turret. It stores the height of
 *   joint point 8 and the positions of the joint points 13 and 17 in the
 *   turret record. When the turret state is not 0 and an object is linked, it
 *   reads the matrix of joint 9, turns its axes, copies the turret matrix to
 *   the linked object and writes the product of the joint matrix and the
 *   turret matrix there.
 * Evidence: The activation of the medic turret at LEVEL_06:0x17FDB0 stores
 *   this address in the callback table of the object. func_076C78 returns a
 *   joint point and func_076A90 a joint matrix by number. The type of the
 *   linked object and the use of the three stored points are not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x182500; one complete USA placement
 */

/* LEVEL_06.REL:0x182500 */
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
    Vec4 dir;
    Vec4 pos;
} Matrix;

typedef struct {
    char pad_00[0x7C];
    Vec3 left_7C;
    Vec3 right_88;
    float height_94;
    char pad_98[0x14];
    Matrix *linked_AC;
} Info;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0xE];
    Info *info_54;
} Obj;

extern void func_076C78(void *obj, float *vec, int id);
extern float func_076A90(void *self, void *dst, int key);
extern void func_11B638(Matrix *out, Matrix *a, Matrix *b);

static __inline__ void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Turn(Matrix *m)
{
    Vec4 up;

    Copy(&up, &m->up);
    Copy(&m->up, &m->dir);
    Copy(&m->dir, &m->right);
    Copy(&m->right, &up);
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->dir.x = m->dir.x;
    out->dir.y = m->dir.y;
    out->dir.z = m->dir.z;
    out->dir.w = m->dir.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

void func_182500(Obj *o)
{
    Vec3 point;
    Matrix joint;
    Info *info = o->info_54;

    func_076C78(o, &point.x, 8);
    info->height_94 = point.y;
    func_076C78(o, &info->left_7C.x, 13);
    func_076C78(o, &info->right_88.x, 17);
    if (o->state_45 != 0 && info->linked_AC != 0) {
        func_076A90(o, &joint, 9);
        Turn(&joint);
        CopyMatrix(info->linked_AC, &o->matrix);
        func_11B638(info->linked_AC, &joint, &o->matrix);
    }
}
