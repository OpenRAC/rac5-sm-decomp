/* RAC5 role
 * Symbol: func_1B0BB0
 * Name: SentryTurretFireBothMuzzles
 * Kind: descriptive
 * Subsystem: Enemies / Sentry turret
 * Confidence: medium
 * Behavior: Fires one shot from each of the turret's two muzzles. The shots
 *   keep the turret's horizontal heading and are tilted to the height of the
 *   focus point; the orientation is completed with two cross products from the
 *   world up vector, and each muzzle offset is transformed into the shot's
 *   position.
 * Evidence: The body lies among the slots of the class SentryTurret01.
 *   func_019938 copies the global focus position, func_123D68 transforms the
 *   offsets D_002302B0 and D_002302C0, and func_1B12D8 creates an object of
 *   the class SentryTurret01Shot from the matrix, the owner and one word of
 *   the turret's setup.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B0BB0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B0BB0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    int damage;
} TurretSetup;

typedef struct {
    Matrix matrix;
    char pad40[0x14];
    TurretSetup *setup;
} Object;

extern Vec3 D_00220E08;
extern Vec3 D_002302B0;
extern Vec3 D_002302C0;

extern float sqrtf(float x);
extern void func_019938(Vec4 *out);
extern void func_123D68(Vec4 *out, const Object *matrix, const Vec3 *point);
extern void *func_1B12D8(Matrix *matrix, Object *owner, int value);

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float inverse = 1.0f / sqrtf(square);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetAffine(Matrix *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->forward.w = 0.0f;
    matrix->position.w = 1.0f;
}

void func_1B0BB0(Object *object)
{
    Vec4 focus;
    Vec4 direction;
    Matrix muzzle;
    TurretSetup *setup = object->setup;
    float length;

    func_019938(&focus);
    direction.x = focus.x - object->matrix.position.x;
    direction.z = focus.z - object->matrix.position.z;
    length = sqrtf(direction.x * direction.x + direction.z * direction.z);
    direction.x = length * object->matrix.forward.x;
    direction.y = focus.y - object->matrix.position.y;
    direction.z = length * object->matrix.forward.z;
    Normalize(&direction);
    muzzle.forward.x = direction.x;
    muzzle.forward.y = 0.0f;
    muzzle.forward.z = direction.z;
    Cross(&muzzle.right, &D_00220E08, (Vec3 *)&muzzle.forward);
    muzzle.right.w = 0.0f;
    Normalize(&muzzle.right);
    Cross(&muzzle.up, (Vec3 *)&muzzle.forward, (Vec3 *)&muzzle.right);
    SetAffine(&muzzle);
    func_123D68(&muzzle.position, object, &D_002302B0);
    func_1B12D8(&muzzle, object, setup->damage);
    func_123D68(&muzzle.position, object, &D_002302C0);
    func_1B12D8(&muzzle, object, setup->damage);
}
