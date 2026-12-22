/* RAC5 role
 * Symbol: func_1BA350
 * Name: EmitFromAttachPoints
 * Kind: inferred
 * Subsystem: Effects / Emission
 * Confidence: medium
 * Behavior: Starts one particle for each point of a definition. A point with
 *   a negative bone uses the object's matrix, any other point uses the bone's
 *   matrix combined with it. The direction runs from the definition's center,
 *   transformed by the object matrix, to the point, falls back to D_00231818
 *   when it is too short, and is paired with a random speed between the two
 *   limits of the definition. The object is not changed and nothing is
 *   returned.
 * Evidence: func_080310 fills the matrix of a bone, func_131790 combines two
 *   matrices into a 3x4 frame and func_132058 is VEC_MulMat4Vec3; func_037E48
 *   receives the system, the index, the frame and the direction with its
 *   speed. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1BA350; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1BA350 */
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
    Vec4 pos;
} Matrix;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
} Frame;

typedef struct {
    Matrix m;
} Obj;

typedef struct {
    int f00;
    int f04;
    int bone;
    int f0C;
} Point;

typedef struct {
    Vec3 center;
    float minSpeed;
    float maxSpeed;
    unsigned int count;
    Point *points;
} Definition;

extern const Vec3 D_00231818;

extern float sqrtf(float x);
extern int rand(void);
extern void func_132058(Vec3 *out, const Matrix *m, const Vec3 *v);
extern float func_080310(Obj *obj, Matrix *out, int bone);
extern void func_131790(Frame *out, const Matrix *a, const Matrix *b);
extern void *func_037E48(void *system, unsigned int index, Frame *frame, Vec4 *velocity, unsigned int color, float scale);

static inline void Copy(Vec3 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void SetFrame(Frame *d, const Matrix *s)
{
    Copy(&d->right, &s->right);
    Copy(&d->up, &s->up);
    Copy(&d->forward, &s->forward);
    Copy(&d->pos, &s->pos);
}

static inline void Sub(Vec4 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void NormalizeOr(Vec4 *v, const Vec3 *other)
{
    float len;
    float inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len < 2.3841858e-7f) {
        v->x = other->x;
        v->y = other->y;
        v->z = other->z;
    } else {
        inv = 1.0f / sqrtf(len);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static inline float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656613e-10f);
}

void func_1BA350(Obj *obj, void *system, Definition *def)
{
    Vec3 center;
    Frame frame;
    union {
        Matrix bone;
        Vec4 velocity;
    } u;
    unsigned int i;

    func_132058(&center, &obj->m, &def->center);
    for (i = 0; i < def->count; i++) {
        const Point *point = &def->points[i];
        int bone = point->bone;

        if (bone < 0) {
            SetFrame(&frame, &obj->m);
        } else {
            func_080310(obj, &u.bone, bone);
            func_131790(&frame, &u.bone, &obj->m);
        }
        Sub(&u.velocity, &frame.pos, &center);
        NormalizeOr(&u.velocity, &D_00231818);
        u.velocity.w = RandomRange(def->minSpeed, def->maxSpeed);
        func_037E48(system, i, &frame, &u.velocity, 0, 1.0f);
    }
}
