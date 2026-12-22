/* RAC5 role
 * Symbol: func_16BA80
 * Name: ThrowPieceAtTarget
 * Kind: inferred
 * Subsystem: Moby / Thrown pieces
 * Confidence: medium
 * Behavior: Creates an object of class 0xD22AC31A at a given point and
 *   throws it. With a target the object is turned towards a point one unit
 *   above the target; without one it is turned to a random level direction
 *   that lies on the side of the object chosen by the third argument. It then
 *   starts the throw and stores the direction in the work record of the
 *   object. Nothing happens when the class is not loaded or the object cannot
 *   be created.
 * Evidence: The class table D_0021B090 followed by func_07E6D8 is the common
 *   creation sequence of this module. func_1DCB70 is the function that
 *   prepares a throw along a direction; it receives one of the two range
 *   tables D_00234E78 and D_00234E60 depending on the presence of a target.
 *   The axes are built with cross products from the reference axis D_0022CB88.
 *   The game object behind the class key is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x16BA80; one complete USA placement
 */

/* LEVEL_07.REL:0x16BA80 */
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
    char pad00[0x24];
    unsigned int signature;
    char pad28[0x1C];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad00[0x10];
    Vec3 direction;
} Work;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    Work *work;
} Moby;

extern ClassTable *D_0021B090;
extern Vec3 D_0022CB88;
extern char D_00234E60[];
extern char D_00234E78[];

extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern Moby *func_07E6D8(MobyClass *mobyClass, unsigned int signature, Matrix *matrix, int alpha);
extern void func_1DCB70(Moby *moby, Work *work, char *ranges, Vec4 *direction, int last);

static __inline__ MobyClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_0021B090->count; i++) {
        if (D_0021B090->classes[i].signature == signature)
            return &D_0021B090->classes[i];
    }
    return 0;
}

static __inline__ Moby *Spawn(unsigned int signature, unsigned int key, Matrix *matrix)
{
    MobyClass *mobyClass = FindClass(signature);

    if (mobyClass == 0)
        return 0;
    return func_07E6D8(mobyClass, key, matrix, 0xFF);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Sub3(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Cross3(Vec4 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize3(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void BuildAxes(Matrix *m, const Vec3 *up)
{
    Cross3(&m->right, up, (Vec3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize3(&m->right);
    Cross3(&m->up, (Vec3 *)&m->forward, (Vec3 *)&m->right);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->position.w = 1.0f;
}

static __inline__ void LookAt(Matrix *m, const Vec4 *goal, const Vec3 *up)
{
    Sub3(&m->forward, goal, &m->position);
    Normalize3(&m->forward);
    m->forward.w = 0.0f;
    BuildAxes(m, up);
}

static __inline__ void LookAlong(Matrix *m, const Vec4 *direction, const Vec3 *up)
{
    Copy4(&m->forward, direction);
    BuildAxes(m, up);
}

static __inline__ void LookAtTop(Matrix *m, const Vec4 *position)
{
    Vec4 goal;

    Copy4(&goal, position);
    goal.y += 1.0f;
    LookAt(m, &goal, &D_0022CB88);
}

void func_16BA80(Matrix *matrix, Vec3 *position, int side, Moby *target)
{
    Moby *moby = Spawn(0xD22AC31A, 0xE41992E7, matrix);
    Work *work;

    if (moby == 0)
        return;
    work = moby->work;
    Copy3((Vec3 *)&moby->matrix.position, position);
    if (target != 0) {
        LookAtTop(&moby->matrix, &target->matrix.position);
        func_1DCB70(moby, work, D_00234E78, &moby->matrix.forward, -1);
    } else {
        Vec4 sideways;

        if (side != 0) {
            sideways.x = moby->matrix.right.x;
            sideways.y = moby->matrix.right.y;
            sideways.z = moby->matrix.right.z;
        } else {
            sideways.x = -moby->matrix.right.x;
            sideways.y = -moby->matrix.right.y;
            sideways.z = -moby->matrix.right.z;
        }
        {
            Vec4 direction = {0.0f, 0.0f, 0.0f, 1.0f};
            float angle;

            angle = 2.0f * Random() * 3.1415927410125732f;
            direction.x = cosf(angle);
            direction.z = sinf(angle);
            if (direction.x * sideways.x + direction.z * sideways.z < 0.0f) {
                direction.x = -direction.x;
                direction.z = -direction.z;
            }
            LookAlong(&moby->matrix, &direction, &D_0022CB88);
            func_1DCB70(moby, work, D_00234E60, &moby->matrix.forward, -1);
        }
    }
    Copy3(&work->direction, (Vec3 *)&moby->matrix.forward);
}
