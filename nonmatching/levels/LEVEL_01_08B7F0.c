/* USA LEVEL_01.REL:0x08B7F0.
 * Pinned GNU EE links 1040 of 1052 bytes. First difference at byte 16.
 * The job reads three vectors per joint and builds the scratchpad matrices
 * used by the local VU matrix multiplier. Retry with recovered pointer and
 * scalar lifetimes across the allocation and matrix calls. The pool and
 * allocator bindings require per-module review before integration. */

typedef struct {
    float x, y, z, w;
} AnimVector;

typedef struct {
    AnimVector row[4];
} AnimMatrix;

typedef struct {
    AnimVector rotation;
    AnimVector translation;
    AnimVector scale;
} AnimJointPose;

typedef struct {
    AnimMatrix matrix;
    unsigned char unused40[4];
    unsigned char parent;
    unsigned char unused45[0xb];
} AnimJoint;

typedef struct {
    unsigned char unused0[4];
    unsigned int joint_count;
    const AnimJoint *joints;
} AnimMatrixJob;

extern char *D_001F6274;
extern AnimMatrix *D_0023B7E0;
extern AnimMatrix D_0023B7F0;
extern int func_08C208(unsigned int bytes);
extern void func_125128(AnimMatrix *out, const AnimMatrix *left, const AnimMatrix *right);

void func_08B7F0(const AnimMatrixJob *job, const AnimJointPose *pose)
{
    AnimMatrix *work = (AnimMatrix *)0x70000000u;
    AnimMatrix *left = (AnimMatrix *)0x70000040u;
    AnimMatrix *right = (AnimMatrix *)0x70000080u;
    AnimVector *rotation = (AnimVector *)0x70000070u;
    AnimVector *translation = (AnimVector *)0x700000c0u;
    AnimVector *scale = (AnimVector *)0x700000d0u;
    AnimVector *unit = (AnimVector *)0x700000e0u;
    AnimMatrix *joint_matrices = (AnimMatrix *)D_001F6274;
    unsigned int bytes = job->joint_count * sizeof(AnimMatrix);
    const AnimJoint *joint = job->joints;
    AnimMatrix *out = (AnimMatrix *)func_08C208(bytes);
    AnimMatrix *end = out + bytes / sizeof(AnimMatrix);

    D_0023B7E0 = out;
    unit->z = 0.00125f;
    unit->w = 1.0f;
    unit->x = 0.00125f;
    unit->y = 0.00125f;
    do {
        const AnimMatrix *parent;
        float x, y, z, w;
        float neg_x, neg_y, neg_z;
        float ax, ay, az, aw, bx, by, bz, bw, cx, cy, cz, cw;
        float tx, ty, tz, sx, sy, sz;

        *rotation = pose->rotation;
        *scale = pose->scale;
        *translation = pose->translation;

        y = rotation->y;
        x = rotation->x;
        z = rotation->z;
        neg_y = -y;
        neg_x = -x;
        w = rotation->w;
        neg_z = -z;

        right->row[1].z = x;
        right->row[2].x = y;
        left->row[0].x = w;
        left->row[0].y = z;
        left->row[0].z = neg_y;
        left->row[0].w = neg_x;
        left->row[1].x = neg_z;
        left->row[1].y = w;
        left->row[1].z = x;
        left->row[1].w = neg_y;
        left->row[2].x = y;
        left->row[2].y = neg_x;
        left->row[2].z = w;
        left->row[2].w = neg_z;
        right->row[0].x = w;
        right->row[0].y = z;
        right->row[0].z = neg_y;
        right->row[0].w = x;
        right->row[1].x = neg_z;
        right->row[1].y = w;
        right->row[1].w = y;
        right->row[2].y = neg_x;
        right->row[2].z = w;
        right->row[2].w = z;
        right->row[3].x = neg_x;
        right->row[3].y = neg_y;
        right->row[3].z = neg_z;
        right->row[3].w = w;
        func_125128(work, right, left);

        tx = translation->x * unit->x;
        sx = scale->x;
        ax = work->row[0].x * sx;
        ay = work->row[0].y * sx;
        az = work->row[0].z * sx;
        ty = translation->y * unit->y;
        sy = scale->y;
        tz = translation->z * unit->z;
        sz = scale->z;
        bx = work->row[1].x * sy;
        by = work->row[1].y * sy;
        bz = work->row[1].z * sy;
        cx = work->row[2].x * sz;
        cy = work->row[2].y * sz;
        cz = work->row[2].z * sz;
        aw = work->row[0].w;
        bw = work->row[1].w;
        cw = work->row[2].w;
        right->row[3].x = tx;
        right->row[3].w = 1.0f;
        right->row[3].y = ty;
        right->row[3].z = tz;

        right->row[0].x = ax;
        right->row[0].y = ay;
        right->row[0].z = az;
        right->row[0].w = aw;
        right->row[1].x = bx;
        right->row[1].y = by;
        right->row[1].z = bz;
        right->row[1].w = bw;
        right->row[2].x = cx;
        right->row[2].y = cy;
        right->row[2].z = cz;
        right->row[2].w = cw;

        if (joint->parent != 0xff)
            parent = (const AnimMatrix *)D_001F6274 + joint->parent;
        else
            parent = &D_0023B7F0;
        func_125128(joint_matrices, right, parent);
        func_125128(out, &joint->matrix, joint_matrices);

        ++pose;
        ++joint;
        ++out;
        ++joint_matrices;
    } while (out != end);
}
