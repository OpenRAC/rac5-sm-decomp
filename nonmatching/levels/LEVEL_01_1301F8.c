/* RAC5 role
 * Symbol: func_1301F8
 * Name: UpdateThrownMeleeObject
 * Kind: inferred
 * Subsystem: Player / Thrown melee object
 * Confidence: medium
 * Behavior: Advances an object that is thrown around the player and comes
 *   back. It turns the object by the current angle, moves it between the
 *   start position, or the owner in the second half of the path, and the
 *   goal by an eased progress value, and reports the objects touched near
 *   two sample points. A hit in the first half reverses the progress. When
 *   the object touches the ground it is lifted or reflected and the first
 *   contact is reported with a position moved towards the camera. Returns 1
 *   when the path is finished or the object is close to its origin.
 * Evidence: func_12F218 is an ease curve, func_01F7D0 moves a sphere out of
 *   the geometry, func_09A700 registers a draw callback, and the only
 *   caller passes the owner matrix and a configuration record and enters
 *   its last state when the result is 1. The names of the object and of the
 *   flag bytes at 0xC6, 0xC8 and 0xC9 are not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1301F8; 17 USA placements
 */

/* USA LEVEL_01.REL:0x1301F8, 1452 bytes, 17 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1452 bytes; 14 differing words by position, 15 after alignment; first difference
 * +0x98. No matching credit.
 * Remaining difference: order only. Retail ends a block right after the angle step with 1.0
 * already loaded. An unread test of the angle against 1.0 there makes the body exact, but
 * 1.0 is also an argument of the minimum that follows, so retail shows no instruction of
 * the test (blocker 19).
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_01:0x1301F8 -- moves a thrown melee object along its outward and return path, reports what it touches and keeps it above the ground; returns 1 when it is back. */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float radius;
} Sphere;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct {
    void *touched[16];
    Matrix start;
    float progress;
    float angle;
    char pad_88[0x10];
    Vec3 goal;
    char pad_A4[0x22];
    unsigned char touched_count;
    char pad_C7;
    unsigned char returning;
    unsigned char reported;
} Throw;

typedef struct {
    float speed;
    float spin;
    int (*touch)(Matrix *object, void *other, Vec3 *point);
    int filter;
} ThrowConfig;

extern Vec3 D_00218280;
extern Matrix D_00217DC0;

extern void func_123F10(Matrix *matrix, float angle);
extern void func_125128(void *dst, void *a, void *b);
extern void func_1241B8(void *a, void *b, float angle);
extern void func_125D40(void *out, void *matrix, void *v);
extern float func_12F218(float amplitude, float phase);
extern void func_09A700(int slot, void (*function)(void), void *context, int layer);
extern void func_130088(void);
extern int func_131298(Throw *throw, Matrix *object, Matrix *owner, Vec3 *points, ThrowConfig *config);
extern int func_01F7D0(float length, Vec3 *out_a, Vec3 *out_b, Vec3 *p, int a, int b);
extern void func_131278(int a0, float *pos);
extern void func_1314B8(int a0);
extern Matrix *func_0011D8(void);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static inline float MinF(float a, float b)
{
    return *Min(&a, &b);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void MulAdd(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void LerpToGoal(Vec3 *d, const Vec3 *a, const Throw *throw, float t)
{
    d->x = (throw->goal.x - a->x) * t + a->x;
    d->y = (throw->goal.y - a->y) * t + a->y;
    d->z = (throw->goal.z - a->z) * t + a->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = LengthSquared(v);
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    k = length / Sqrt(square);
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Return(Throw *throw)
{
    if (!throw->returning) {
        throw->touched_count = 0;
        throw->returning = 1;
    }
}

static inline void Bounce(Throw *throw)
{
    if (throw->progress < 0.5f) {
        throw->progress = 1.0f - throw->progress;
        Return(throw);
    }
}

static inline void Report(Throw *throw, Matrix *object, Vec3 *pos)
{
    func_131278((int)object, &pos->x);
    throw->reported = 1;
    func_1314B8((int)object);
}

int func_1301F8(Throw *throw, Matrix *object, Matrix *owner, ThrowConfig *config)
{
    Matrix rotation;
    Vec3 offset;
    Vec3 from;
    Vec3 points[2];
    Sphere sphere;
    Vec3 ground;
    Vec3 view;
    float t;
    int finished = 0;

    func_123F10(&rotation, throw->angle);
    func_125128(object, &rotation, &throw->start);
    Copy(&offset, &D_00218280);
    func_1241B8(&offset, &offset, throw->angle);
    func_125D40(&offset, owner, &offset);
    throw->angle += config->spin;
    throw->progress = MinF(1.0f, throw->progress + config->speed);
    if (throw->progress >= 0.5f) {
        Copy(&from, &owner->pos);
        from.y += 0.3f;
    } else {
        Add(&from, &throw->start.pos, &offset);
    }
    t = func_12F218(1.0f, throw->progress);
    LerpToGoal(&object->pos, &from, throw, t);
    if (throw->progress >= 1.0f) {
        finished = 1;
    } else if (throw->progress >= 0.5f) {
        Return(throw);
        if (DistanceSquared(&object->pos, &from) < 1.0f)
            finished = 1;
    }
    func_09A700(10, func_130088, object, 0);
    MulAdd(&points[0], &object->pos, &object->right, 0.25f);
    MulAdd(&points[1], &object->pos, &object->right, -0.25f);
    if (func_131298(throw, object, owner, points, config)) {
        Bounce(throw);
        if (!throw->reported)
            Report(throw, object, &object->pos);
    } else {
        Copy(&sphere.pos, &object->pos);
        sphere.radius = 0.3f;
        if (func_01F7D0(0.3f, &sphere.pos, &ground, &sphere.pos, 0x828, 0)) {
            if (ground.y - object->pos.y > -0.01f) {
                Copy(&object->pos, &sphere.pos);
                Bounce(throw);
                if (!throw->reported) {
                    Matrix *camera = func_0011D8() ? func_0011D8() : &D_00217DC0;

                    Sub(&view, &camera->pos, &ground);
                    SetLength(&view, 0.5f);
                    Add(&ground, &ground, &view);
                    func_131278((int)object, &ground.x);
                    throw->reported = 1;
                    func_1314B8((int)object);
                }
            } else {
                object->pos.y = ground.y + 0.3f;
                if (throw->progress < 0.5f)
                    throw->goal.y = object->pos.y;
            }
        }
    }
    return finished;
}
