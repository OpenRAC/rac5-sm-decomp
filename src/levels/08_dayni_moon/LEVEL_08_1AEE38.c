/* RAC5 role
 * Symbol: func_1AEE38
 * Name: BuildAimRotation
 * Kind: inferred
 * Subsystem: Animation / Aim rotation
 * Confidence: medium
 * Behavior: Builds an orthogonal basis whose first axis is the given
 *   direction, using the constant vector D_00261B08 to find the other two
 *   axes. It multiplies the basis with the inverse of the parent matrix,
 *   normalizes the three rows of the product and writes the result as a
 *   quaternion. The fourth argument is not read. Returns nothing.
 * Evidence: func_137AC8 writes an inverse of a matrix's upper three rows,
 *   func_135CC0 multiplies two three-row matrices and func_1343A8 is the
 *   accepted matrix to quaternion conversion. The caller at LEVEL_08:0x1AF188
 *   passes a joint's rotation as output together with a target direction and a
 *   joint number.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AEE38; one complete USA placement
 */

/* LEVEL_08.REL:0x1AEE38 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[3];
} Matrix3;

typedef struct {
    float m[16];
} Matrix4;

typedef struct {
    float x, y, z, w;
} Quaternion;

extern const Vec3 D_00261B08;
extern float sqrtf(float value);
extern void func_137AC8(Matrix3 *out, const Matrix4 *in, int unused);
extern void func_135CC0(Matrix3 *out, const Matrix3 *a, const Matrix3 *b);
extern void func_1343A8(Quaternion *out, const Matrix3 *in);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

void func_1AEE38(Quaternion *out, const Matrix4 *parent, const Vec3 *direction, int joint)
{
    Matrix3 basis;
    Matrix3 inverse;
    Matrix3 local;

    Copy(&basis.row[0], direction);
    Cross(&basis.row[2], &basis.row[0], &D_00261B08);
    Normalize(&basis.row[2]);
    Cross(&basis.row[1], &basis.row[2], &basis.row[0]);
    func_137AC8(&inverse, parent, 0);
    func_135CC0(&local, &basis, &inverse);
    Normalize(&local.row[0]);
    Normalize(&local.row[1]);
    Normalize(&local.row[2]);
    func_1343A8(out, &local);
}
