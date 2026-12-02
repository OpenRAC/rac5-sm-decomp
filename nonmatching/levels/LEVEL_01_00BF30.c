/* USA LEVEL_01.REL:0x00BF30. gnu-ee-trial-divpad links 1644 of 1508 bytes.
 * 407 differing words, first at +0x0. No matching credit.
 * Recover corner and face copy lifetimes and trace the retail center calculation.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 value;
    float w;
} Vec4;

typedef struct {
    Vec4 x, y, z, translation;
} Matrix;

typedef struct {
    float values[9];
} Rotation;

typedef struct {
    float values[9];
    Vec3 extent;
} Box;

extern void func_1266E0(Rotation *, const Rotation *, int);
extern void func_124E58(Matrix *, const Box *, const Rotation *);
extern void func_125F30(Vec3 *, const Matrix *, const Vec3 *, int);
extern void func_00BE00(float *, Vec3 *, Vec3 *, const Vec3 *, const Vec3 *,
                        float, float, float, float, float);
extern void func_125C08(Vec3 *, const Rotation *, const Vec3 *);

static __inline__ Vec3 opposite(Vec3 vector)
{
    Vec3 result;
    result.x = -vector.x;
    result.y = -vector.y;
    result.z = -vector.z;
    return result;
}

int func_00BF30(float *distance, Vec3 *point, Vec3 *normal, const Box *box,
                 const Rotation *frame, float length, float start, float radius,
                 float limit_x, float limit_y)
{
    const float x = box->extent.x;
    const float y = box->extent.y;
    const float z = box->extent.z;
    Vec3 corners[8];
    Vec3 face[4];
    Matrix transform;
    Rotation inverse;
    Vec3 hit;
    Vec3 outward;
    float best;
    unsigned int outside = 0x3f;
    int i;

    corners[0].x = -x;
    corners[0].y = -y;
    corners[0].z = -z;
    corners[1].x = -x;
    corners[1].y = -y;
    corners[1].z = z;
    corners[2].x = -x;
    corners[2].y = y;
    corners[2].z = z;
    corners[3].x = -x;
    corners[3].y = y;
    corners[3].z = -z;
    corners[4].x = x;
    corners[4].y = -y;
    corners[4].z = -z;
    corners[5].x = x;
    corners[5].y = y;
    corners[5].z = -z;
    corners[6].x = x;
    corners[6].y = y;
    corners[6].z = z;
    corners[7].x = x;
    corners[7].y = -y;
    corners[7].z = z;

    func_1266E0(&inverse, frame, 0);
    func_124E58(&transform, box, &inverse);
    func_125F30(corners, &transform, corners, 8);
    for (i = 0; i < 8; ++i) {
        if (-radius < corners[i].x) outside &= ~1u;
        if (corners[i].x < radius) outside &= ~2u;
        if (-radius < corners[i].y) outside &= ~4u;
        if (corners[i].y < radius) outside &= ~8u;
        if (0.0f < corners[i].z) outside &= ~16u;
        if (corners[i].z < length) outside &= ~32u;
    }
    if (outside != 0) {
        return 0;
    }

    best = 10000.0f;
    if (transform.x.value.z < 0.0f) {
        outward = opposite(transform.x.value);
        func_00BE00(&best, &hit, normal, corners, &outward, length, start, radius, limit_x, limit_y);
    } else {
        func_00BE00(&best, &hit, normal, &corners[4], &transform.x.value,
                    length, start, radius, limit_x, limit_y);
    }

    if (transform.y.value.z < 0.0f) {
        face[0] = corners[0];
        face[1] = corners[4];
        face[2] = corners[7];
        face[3] = corners[1];
        outward = opposite(transform.y.value);
        func_00BE00(&best, &hit, normal, face, &outward, length, start, radius, limit_x, limit_y);
    } else {
        face[0] = corners[2];
        face[1] = corners[6];
        face[2] = corners[5];
        face[3] = corners[3];
        func_00BE00(&best, &hit, normal, face, &transform.y.value,
                    length, start, radius, limit_x, limit_y);
    }

    if (transform.z.value.z < 0.0f) {
        face[0] = corners[0];
        face[1] = corners[3];
        face[2] = corners[5];
        face[3] = corners[4];
        outward = opposite(transform.z.value);
        func_00BE00(&best, &hit, normal, face, &outward, length, start, radius, limit_x, limit_y);
    } else {
        face[0] = corners[2];
        face[1] = corners[1];
        face[2] = corners[7];
        face[3] = corners[6];
        func_00BE00(&best, &hit, normal, face, &transform.z.value,
                    length, start, radius, limit_x, limit_y);
    }

    if (best == 10000.0f) {
        return 0;
    }
    *distance = best;
    func_125C08(point, frame, &hit);
    return 1;
}
