/* Retained reconstruction for LEVEL_02.REL [0x171728, 0x171A3C).
 *
 * The gnu-ee-trial-divpad SN link emitted 768 of 788 bytes. 187 words differ. First
 * difference +0x0.
 *
 * Object pointer plus low-byte timer. Five local calls and ordered rand, cosf, sqrtf and
 * sinf imports. The live matrix temporary supplies the transformed origin.
 *
 * The full matrix copy shares its live translation with the point transform.
 *
 * Recover the matrix copy and effect-definition search scheduling. Bind the five local call
 * roles and moved effect data independently for each placement.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float basis[12];
    Vec3 position;
    float w;
} Matrix;

typedef struct {
    Matrix matrix;
    unsigned char pad40[0x18];
    void *motion;
    unsigned char pad5c[0x1b];
    unsigned char timer;
} Object;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int type;
    unsigned char pad28[0x1c];
} EffectDef;

typedef struct {
    unsigned char pad00[0x34];
    EffectDef *definitions;
    unsigned int count;
} EffectTable;

extern EffectTable *D_0021BD50;
extern Vec3 D_00235758;
extern unsigned int D_00235768[4];
extern float D_00235790[];
extern int D_002357A8[4];

extern void func_12C1D8(Vec3 *, const Matrix *, const Vec3 *);
extern Object *func_082E40(EffectDef *, unsigned int, Object *, int);
extern float func_083780(Object *, Matrix *, int);
extern void func_12B268(Matrix *, const Matrix *, const Matrix *);
extern void func_1E48B8(Object *, void *, const float *, const Vec3 *, signed char);
extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);

void func_171728(Object *owner, unsigned char timer)
{
    Matrix transformed = owner->matrix;
    Vec3 direction;
    unsigned int i, index;
    const float tiny = 2.384185791015625e-7f;

    func_12C1D8(&transformed.position, &owner->matrix, &D_00235758);
    transformed.w = 1.0f;
    for (i = 0; i < 4; ++i) {
        unsigned int variant = D_00235768[i];
        EffectDef *definition = 0;
        Object *child;
        float angle, xz_scale, length_squared;

        for (index = 0; index < D_0021BD50->count; ++index) {
            if (D_0021BD50->definitions[index].type == 0xbbf1a172) {
                definition = &D_0021BD50->definitions[index];
                break;
            }
        }
        if (!definition)
            continue;
        child = func_082E40(definition, variant, 0, 255);
        if (!child)
            continue;

        func_083780(owner, &child->matrix, D_002357A8[i]);
        func_12B268(&child->matrix, &child->matrix, &owner->matrix);
        direction.x = child->matrix.position.x - transformed.position.x;
        direction.z = child->matrix.position.z - transformed.position.z;
        angle = ((float)rand() * 4.656612873077393e-10f) * 0.261799395f + 0.785398185f;
        xz_scale = cosf(angle);
        length_squared = direction.x * direction.x + direction.z * direction.z;
        if (!(length_squared < tiny)) {
            xz_scale /= sqrtf(length_squared);
            direction.x *= xz_scale;
            direction.z *= xz_scale;
        }
        direction.y = sinf(angle);
        func_1E48B8(child, child->motion, D_00235790, &direction, -1);
        child->timer = timer;
    }
}
