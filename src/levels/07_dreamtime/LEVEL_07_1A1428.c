/* RAC5 role
 * Symbol: func_1A1428
 * Name: StartEffectAtObject
 * Kind: inferred
 * Subsystem: Effects / Placement
 * Confidence: medium
 * Behavior: Builds a matrix from the fixed matrix D_0022CAC0, replaces its
 *   position by the position of the object raised by the second argument, and
 *   passes it to func_0734A0 with two fixed records. Returns nothing.
 * Evidence: The object position is read at 0x30 to 0x38. func_0734A0
 *   receives a matrix and two records in several callers, where it is used to
 *   start an effect. What D_003AC808 and D_00223F30 describe is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A1428; one complete USA placement
 */

/* LEVEL_07.REL:0x1A1428 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 front;
    float front_w;
    Vec3 pos;
    float pos_w;
} Matrix;

typedef struct Object {
    Matrix matrix;
} Object;

extern Matrix D_0022CAC0;
extern char D_003AC808[];
extern char D_00223F30[];

extern void func_0734A0(Matrix *matrix, char *entry, char *config);

static inline void SetMatrix(Matrix *m,
                             float fx, float fy, float fz, float fw,
                             float rx, float ry, float rz, float rw,
                             float ux, float uy, float uz, float uw,
                             float px, float py, float pz, float pw)
{
    m->front.x = fx;
    m->front.y = fy;
    m->front.z = fz;
    m->front_w = fw;
    m->right.x = rx;
    m->right.y = ry;
    m->right.z = rz;
    m->right_w = rw;
    m->up.x = ux;
    m->up.y = uy;
    m->up.z = uz;
    m->up_w = uw;
    m->pos.x = px;
    m->pos.y = py;
    m->pos.z = pz;
    m->pos_w = pw;
}

static inline void CopyMatrix(Matrix *out, const Matrix *m)
{
    SetMatrix(out,
              m->front.x, m->front.y, m->front.z, m->front_w,
              m->right.x, m->right.y, m->right.z, m->right_w,
              m->up.x, m->up.y, m->up.z, m->up_w,
              m->pos.x, m->pos.y, m->pos.z, m->pos_w);
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void func_1A1428(Object *object, float height)
{
    Matrix matrix;

    CopyMatrix(&matrix, &D_0022CAC0);
    Copy(&matrix.pos, &object->matrix.pos);
    matrix.pos.y += height;
    func_0734A0(&matrix, D_003AC808, D_00223F30);
}
