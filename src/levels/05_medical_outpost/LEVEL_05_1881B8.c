/* RAC5 role
 * Symbol: func_1881B8
 * Name: PlaceViewBeforeObject
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl05MiniBoss
 * Confidence: medium
 * Behavior: Places the shared matrix D_0038E370 on the line in front of an
 *   object. The distance goes from 20 to 15 units by a smooth step of the
 *   timer of the object. The matrix is raised to twice the height value above
 *   the object and turned to look at the object horizontally, with a complete
 *   basis built from the up vector D_00206D88.
 * Evidence: Both callers belong to the update code of the Lvl05MiniBoss
 *   class. The basis is normalized and its fourth column is cleared, as for a
 *   camera or an attached transform; which system reads D_0038E370 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1881B8; one complete USA placement
 */

/* LEVEL_05.REL:0x1881B8 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Object {
    char pad_00[0x14];
    float height;
    char pad_18[8];
    Vec4 forward;
    Vec4 position;
    char pad_40[0x30];
    float time;
} Object;

extern Matrix D_0038E370;
extern Vec4 D_00206D88;
extern float sqrtf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.3841858e-07f)) {
        float inverse = 1.0f / Sqrt(squared);

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static inline void CompleteBasis(Matrix *m, const Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static inline void LookAt(Matrix *m, const Vec4 *target, const Vec4 *up)
{
    Sub(&m->forward, target, &m->position);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    CompleteBasis(m, up);
}

static inline float Ease(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    square = t * t;
    return (*to - *from) * (square * -2.0f * t + square * 3.0f) + *from;
}

static inline void EaseVector(Vec4 *out, const Vec4 *from, const Vec4 *to, float t)
{
    out->x = Ease(&from->x, &to->x, t);
    out->y = Ease(&from->y, &to->y, t);
    out->z = Ease(&from->z, &to->z, t);
}

void func_1881B8(Object *object)
{
    Matrix *view = &D_0038E370;
    Vec4 from;
    Vec4 to;

    AddScaled(&from, &object->position, &object->forward, 20.0f);
    AddScaled(&to, &object->position, &object->forward, 15.0f);
    EaseVector(&view->position, &from, &to, object->time);
    {
        Vec4 target = { 0.0f };

        target.w = 1.0f;
        Copy(&target, &object->position);
        view->position.y = target.y + object->height * 2.0f;
        target.y = view->position.y;
        LookAt(view, &target, &D_00206D88);
    }
}
