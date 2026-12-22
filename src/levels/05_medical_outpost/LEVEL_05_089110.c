/* RAC5 role
 * Symbol: func_089110
 * Name: BuildJointMatrices
 * Kind: descriptive
 * Subsystem: Animation / Joints
 * Confidence: high
 * Behavior: Reserves one matrix per joint and fills them from the current
 *   pose. For each joint it builds the rotation matrix from the quaternion as
 *   a product of two 4x4 matrices, scales its rows, adds the translation
 *   multiplied by 0.00125, and multiplies by the matrix of the parent joint,
 *   or by D_002276B0 when the parent index is 0xFF. The world matrix is kept
 *   for the children, and its product with the joint's bind matrix is the
 *   output.
 * Evidence: The accepted ANIM_End calls this function, func_089AD8 reserves
 *   space from the joint matrix buffers, and func_120DF0 multiplies two
 *   matrices. The scratchpad memory holds the temporary matrices.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x089110; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x089110 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 row[4];
} Matrix;

typedef struct Pose {
    Vec4 rotation_00;
    Vec4 scale_10;
    Vec4 translation_20;
} Pose;

typedef struct Joint {
    Matrix inverse_00;
    char pad_40[4];
    unsigned char parent_44;
    char pad_45[0x50 - 0x45];
} Joint;

typedef struct Skeleton {
    char pad_00[4];
    unsigned int count_04;
    Joint *joints_08;
} Skeleton;

extern Matrix *D_001E55F4;
extern Matrix *D_002276A0;
extern Matrix D_002276B0;
extern int func_089AD8(unsigned int bytes);
extern void func_120DF0(Matrix *out, Matrix *left, Matrix *right);

static __inline__ void Set(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

void func_089110(Skeleton *skeleton, Pose *pose)
{
    Matrix *product = (Matrix *)0x70000000;
    Matrix *left = (Matrix *)0x70000040;
    Matrix *right = (Matrix *)0x70000080;
    Vec4 *rotation = (Vec4 *)0x70000070;
    Vec4 *translation = (Vec4 *)0x700000C0;
    Vec4 *scale = (Vec4 *)0x700000D0;
    Vec4 *unit;
    Matrix *world = D_001E55F4;
    unsigned int bytes = skeleton->count_04 * sizeof(Matrix);
    Joint *joint = skeleton->joints_08;
    Joint *bind;
    Matrix *out;
    Matrix *end;

    D_002276A0 = (Matrix *)func_089AD8(bytes);
    unit = (Vec4 *)0x700000E0;
    out = D_002276A0;
    Set(unit, 0.00125f, 0.00125f, 0.00125f, 1.0f);
    end = (Matrix *)((char *)out + bytes);
    bind = joint;
    do {
        Matrix *parent;
        float x, y, z, w;

        *rotation = pose->rotation_00;
        *scale = pose->scale_10;
        *translation = pose->translation_20;
        y = rotation->y;
        x = rotation->x;
        z = rotation->z;
        w = rotation->w;
        left->row[0].x = w;
        left->row[0].y = z;
        left->row[0].z = -y;
        left->row[0].w = -x;
        left->row[1].x = -z;
        left->row[1].y = w;
        left->row[1].z = x;
        left->row[1].w = -y;
        left->row[2].x = y;
        left->row[2].y = -x;
        left->row[2].z = w;
        left->row[2].w = -z;
        right->row[0].x = w;
        right->row[0].y = z;
        right->row[0].z = -y;
        right->row[0].w = x;
        right->row[1].x = -z;
        right->row[1].y = w;
        right->row[1].z = x;
        right->row[1].w = y;
        right->row[2].x = y;
        right->row[2].y = -x;
        right->row[2].z = w;
        right->row[2].w = z;
        right->row[3].x = -x;
        right->row[3].y = -y;
        right->row[3].z = -z;
        right->row[3].w = w;
        func_120DF0(product, right, left);
        right->row[3].x = translation->x * unit->x;
        right->row[3].y = translation->y * unit->y;
        right->row[3].z = translation->z * unit->z;
        right->row[3].w = 1.0f;
        right->row[0].x = product->row[0].x * scale->x;
        right->row[0].y = product->row[0].y * scale->x;
        right->row[0].z = product->row[0].z * scale->x;
        right->row[0].w = product->row[0].w;
        right->row[1].x = product->row[1].x * scale->y;
        right->row[1].y = product->row[1].y * scale->y;
        right->row[1].z = product->row[1].z * scale->y;
        right->row[1].w = product->row[1].w;
        right->row[2].x = product->row[2].x * scale->z;
        right->row[2].y = product->row[2].y * scale->z;
        right->row[2].z = product->row[2].z * scale->z;
        right->row[2].w = product->row[2].w;
        if (joint->parent_44 != 0xFF)
            parent = D_001E55F4 + joint->parent_44;
        else
            parent = &D_002276B0;
        func_120DF0(world, right, parent);
        func_120DF0(out, &bind->inverse_00, world);
        joint++;
        out++;
        pose++;
        bind++;
        world++;
    } while (end != out);
}
