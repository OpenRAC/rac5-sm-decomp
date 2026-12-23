/* RAC5 role
 * Symbol: func_00BB20
 * Name: SweepSphereBox
 * Kind: inferred
 * Subsystem: Collision / Queries
 * Confidence: medium
 * Behavior: Moves an oriented box into the space of a matrix and rejects it
 *   when all eight corners lie outside a square column of the given half width
 *   between depth 0 and the given depth. Otherwise it tests the one face of
 *   each axis pair that faces the origin, keeps the nearest hit, and returns 1
 *   with the distance, the hit point rotated by the matrix and the normal left
 *   by func_00B9F0; it returns 0 when no face is hit. The integer argument, 1
 *   or 0 in the known calls, is not read.
 * Evidence: func_104230 and func_103210 build the box axes in the local
 *   space, func_103BB8 transforms the eight corners, and func_00B9F0 keeps the
 *   nearest hit of a plane test together with its normal. That the moving
 *   shape is a sphere of radius f14 is inferred from the column test.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x00BB20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x00BB20 */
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
    Vec4 position;
} Matrix;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Axes;

typedef struct {
    Axes axes;
    Vec3 center;
    Vec3 half;
} Box;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Rotation;

extern void func_00B9F0(float *best, Vec4 *hit, Vec3 *normal, Vec3 *quad, Vec4 *axis, float *matrix, float f12, float f13, float f14, float f15, float f16);
extern void func_103210(Matrix *out, Box *axes, Rotation *matrix);
extern void func_103920(Vec3 *out, float *matrix, Vec4 *in);
extern void func_103BB8(Vec3 *out, Matrix *matrix, Vec3 *in, int count);
extern void func_104230(Rotation *out, float *matrix, int flag);
extern void func_104478(Vec4 *out, float *matrix, Vec3 *in, int flag);

static inline void Negate(Vec4 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void MakeCorners(Vec3 *corners, const Box *box)
{
    float x = box->half.x;
    float y = box->half.y;
    float z = box->half.z;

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
}

int func_00BB20(float *distance, Vec3 *point, Vec3 *normal, Box *box, float *matrix, int both_sides, float depth, float f13, float radius, float f15, float f16)
{
    Vec3 corners[8];
    Matrix local;
    Rotation inverse;
    Vec4 hit;
    Vec4 axis;
    Vec3 face[4];
    float best;
    int outside;
    unsigned int i;

    MakeCorners(corners, box);
    func_104230(&inverse, matrix, 0);
    func_103210(&local, box, &inverse);
    func_104478(&local.position, matrix, &box->center, 0);
    func_103BB8(corners, &local, corners, 8);
    outside = 0x3F;
    for (i = 0; i < 8; i++) {
        if (corners[i].x > -radius)
            outside &= ~1;
        if (corners[i].x < radius)
            outside &= ~2;
        if (corners[i].y > -radius)
            outside &= ~4;
        if (corners[i].y < radius)
            outside &= ~8;
        if (corners[i].z > 0.0f)
            outside &= ~0x10;
        if (corners[i].z < depth)
            outside &= ~0x20;
    }
    if (outside != 0)
        return 0;
    best = 10000.0f;
    if (local.right.z < 0.0f) {
        Negate(&axis, &local.right);
        func_00B9F0(&best, &hit, normal, &corners[0], &axis, matrix, depth, f13, radius, f15, f16);
    } else {
        func_00B9F0(&best, &hit, normal, &corners[4], &local.right, matrix, depth, f13, radius, f15, f16);
    }
    if (local.up.z < 0.0f) {
        face[0] = corners[0];
        face[1] = corners[4];
        face[2] = corners[7];
        face[3] = corners[1];
        Negate(&axis, &local.up);
        func_00B9F0(&best, &hit, normal, face, &axis, matrix, depth, f13, radius, f15, f16);
    } else {
        face[0] = corners[2];
        face[1] = corners[6];
        face[2] = corners[5];
        face[3] = corners[3];
        func_00B9F0(&best, &hit, normal, face, &local.up, matrix, depth, f13, radius, f15, f16);
    }
    if (local.forward.z < 0.0f) {
        face[0] = corners[0];
        face[1] = corners[3];
        face[2] = corners[5];
        face[3] = corners[4];
        Negate(&axis, &local.forward);
        func_00B9F0(&best, &hit, normal, face, &axis, matrix, depth, f13, radius, f15, f16);
    } else {
        face[0] = corners[2];
        face[1] = corners[1];
        face[2] = corners[7];
        face[3] = corners[6];
        func_00B9F0(&best, &hit, normal, face, &local.forward, matrix, depth, f13, radius, f15, f16);
    }
    if (best == 10000.0f)
        return 0;
    *distance = best;
    func_103920(point, matrix, &hit);
    return 1;
}
