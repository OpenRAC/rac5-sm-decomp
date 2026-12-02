/* USA LEVEL_24:0x171450. Aims the basis at the target or rotates it
 * incrementally, then rebuilds the other two axes.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { Vec4 right, up, forward, position; } Basis;

extern Vec3 D_001E8C08;
extern void func_11BE80(Vec4 *, Vec4 *, const Vec3 *, float);

static __inline__ void Unit(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.3841858e-7f)) {
        float inverse = 1.0f / __builtin_sqrtf(length2);
        v->x *= inverse;
        v->z *= inverse;
        v->y *= inverse;
    }
}

static __inline__ void RebuildRight(Basis *basis)
{
    Vec3 *f = &basis->forward.xyz;
    Vec3 *r = &basis->right.xyz;

    r->x = D_001E8C08.y * f->z - D_001E8C08.z * f->y;
    r->y = D_001E8C08.z * f->x - D_001E8C08.x * f->z;
    basis->right.w = 0.0f;
    r->z = D_001E8C08.x * f->y - D_001E8C08.y * f->x;
    Unit(r);
}

int func_171450(Basis *basis, const Vec3 *target, float angle, float threshold)
{
    Vec3 aim;
    Vec4 rotated;
    Vec3 *f = &basis->forward.xyz;
    Vec3 *r = &basis->right.xyz;
    float alignment;
    int turned;

    aim.x = target->x - basis->position.xyz.x;
    aim.y = target->y - basis->position.xyz.y;
    aim.z = target->z - basis->position.xyz.z;
    Unit(&aim);
    alignment = f->x * aim.x + f->y * aim.y + f->z * aim.z;
    if (alignment < threshold) {
        if (alignment < 0.0f) {
            aim.y = 0.0f;
            Unit(&aim);
        }
        func_11BE80(&rotated, &basis->forward, &aim, angle);
        Unit(&rotated.xyz);
        f->x = rotated.xyz.x;
        f->y = rotated.xyz.y;
        f->z = rotated.xyz.z;
        RebuildRight(basis);
        turned = 1;
    } else {
        f->x = aim.x;
        f->z = aim.z;
        f->y = aim.y;
        RebuildRight(basis);
        turned = 0;
    }
    basis->up.xyz.x = f->y * r->z - f->z * r->y;
    basis->up.xyz.y = f->z * r->x - f->x * r->z;
    basis->up.xyz.z = f->x * r->y - f->y * r->x;
    basis->up.w = 0.0f;
    return turned;
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_24 1252/1252 bytes, 261 differing words, first at +0x8.
 * Reopening condition
 * Recover the two branch-local FP axis-normalization and transform paths
 * before merging any expressions.
 */
