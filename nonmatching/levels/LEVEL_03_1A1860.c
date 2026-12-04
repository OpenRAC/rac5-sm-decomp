/* USA LEVEL_03.REL:1A1860. Constructs a basis from two transformed points on the parent.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:1A1860: 888/968 linked bytes,
 * 234 differing words, first difference +0x0.
 * Reopen when the following can be tested. Tie the variable-length basis
 * pointer table to its initializer and recover the cross-product and copy
 * ordering.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

struct Basis {
    Vec3 x;
    float xw;
    Vec3 y;
    float yw;
    Vec3 z;
    float zw;
    Vec3 position;
    float w;
};

struct LocalState {
    char pad00[0x20];
    Vec3 first;
    char pad2c[4];
    Vec3 second;
    char pad3c[0x60];
    unsigned char index;
    char pad9d[0x1b];
    struct Basis *basis[0];
};

struct Obj {
    Mat4 transform;
    char pad40[0x14];
    struct LocalState *state;
};

extern Vec3 D_00230D88;
extern void func_124060(Vec3 *dst, Mat4 *mat, Vec3 *point);
extern float sqrtf(float x);

static __inline__ void Normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.384185791015625e-7f)) {
        float inv = 1.0f / sqrtf(length2);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_1A1860(struct Obj *o)
{
    struct LocalState *state = o->state;
    struct Basis *basis;
    Vec3 *x;

    func_124060(&state->first, &o->transform, &state->first);
    func_124060(&state->second, &o->transform, &state->second);
    basis = state->basis[state->index];
    basis->position.x = state->first.x;
    basis->position.y = state->first.y;
    basis->position.z = state->first.z;
    x = &basis->x;
    x->x = state->second.x - state->first.x;
    x->y = state->second.y - state->first.y;
    x->z = state->second.z - state->first.z;
    Normalize(x);
    if (x->y > 0.9f) {
        Vec3 up;
        up.x = o->transform.m[8];
        up.y = o->transform.m[9];
        up.z = o->transform.m[10];
        Cross(&basis->z, &up, x);
    } else {
        Cross(&basis->z, &D_00230D88, x);
    }
    Normalize(&basis->z);
    Cross(&basis->y, &basis->z, x);
    basis->position.x += basis->y.x * -0.82f;
    basis->position.y += basis->y.y * -0.82f;
    basis->position.z += basis->y.z * -0.82f;
    basis->position.x += x->x;
    basis->position.y += x->y;
    basis->position.z += x->z;
}
