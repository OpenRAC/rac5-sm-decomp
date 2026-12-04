/* USA LEVEL_08:0x1AEE38, 844-byte body.
 * gnu-ee-trial-divpad, gnu-ee-trial, -O2 -G0. 844 bytes, 44 differing words,
 * first difference +0x24.
 * Reopen: Reconcile the accepted wrapper argument counts and recover the
 * original scalar load order in the first cross product and normalization.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float row[3][4];
} PaddedMatrix;

typedef struct {
    Vec3 row[3];
} Matrix;

typedef struct {
    float x, y, z, w;
} Quaternion;

extern Vec3 D_00261B08;
extern float sqrtf(float value);
extern void func_137AC8(Matrix *out, const PaddedMatrix *matrix, int unused);
extern void func_135CC0(Matrix *out, const Matrix *first, const Matrix *second);
extern void func_1343A8(Quaternion *out, const Matrix *matrix);

static inline void normalize(float *x, float *y, float *z)
{
    float lengthSquared = *x * *x + *y * *y + *z * *z;
    float factor;

    if (lengthSquared < 2.384185791015625e-7f)
        return;
    factor = 1.0f / sqrtf(lengthSquared);
    *x *= factor;
    *z *= factor;
    *y *= factor;
}

void func_1AEE38(Quaternion *out, const PaddedMatrix *matrix,
                 const Vec3 *direction, int joint)
{
    Matrix basis, inverse, result;

    basis.row[0].x = direction->x;
    basis.row[0].y = direction->y;
    basis.row[0].z = direction->z;
    basis.row[2].z = direction->x * D_00261B08.y - direction->y * D_00261B08.x;
    basis.row[2].y = direction->z * D_00261B08.x - direction->x * D_00261B08.z;
    basis.row[2].x = direction->y * D_00261B08.z - direction->z * D_00261B08.y;
    normalize(&basis.row[2].x, &basis.row[2].y, &basis.row[2].z);
    basis.row[1].x = basis.row[2].y * basis.row[0].z - basis.row[2].z * basis.row[0].y;
    basis.row[1].y = basis.row[2].z * basis.row[0].x - basis.row[2].x * basis.row[0].z;
    basis.row[1].z = basis.row[2].x * basis.row[0].y - basis.row[2].y * basis.row[0].x;

    func_137AC8(&inverse, matrix, 0);
    func_135CC0(&result, &basis, &inverse);
    normalize(&result.row[0].x, &result.row[0].y, &result.row[0].z);
    normalize(&result.row[1].x, &result.row[1].y, &result.row[1].z);
    normalize(&result.row[2].x, &result.row[2].y, &result.row[2].z);
    func_1343A8(out, &result);
}
